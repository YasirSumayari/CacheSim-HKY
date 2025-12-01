#include "Cache.h"
#include <cmath>
#include <algorithm>

Cache::Cache(int sizeBytes, int blockSizeBytes, int assoc, const std::string& policy)
    : sizeBytes(sizeBytes), blockSizeBytes(blockSizeBytes), assoc(assoc), replacementPolicy(policy) {

    numSets = sizeBytes / (blockSizeBytes * assoc);
    sets.resize(numSets, std::vector<Block>(assoc));
    lruLists.resize(numSets);

    for (auto& list : lruLists) list.clear();
}

unsigned int Cache::getTag(unsigned int addr) const {
    return addr / blockSizeBytes;
}

unsigned int Cache::getIndex(unsigned int addr) const {
    return (addr / blockSizeBytes) % numSets;
}

bool Cache::access(unsigned int address) {
    unsigned int tag = getTag(address);
    unsigned int index = getIndex(address);

    auto& set = sets[index];
    auto& lruList = lruLists[index];

    for (auto& block : set) {
        if (block.valid && block.tag == tag) {
            hits++;
            if (replacementPolicy == "LRU") {
                lruList.erase(block.lruIt);
                lruList.push_front(tag);
                block.lruIt = lruList.begin();
            }
            return true;
        }
    }

    misses++;
    handleMiss(address, index, tag);
    return false;
}

void Cache::handleMiss(unsigned int addr, unsigned int index, unsigned int tag) {
    auto& set = sets[index];
    auto& lruList = lruLists[index];

    for (auto& block : set) {
        if (!block.valid) {
            block.valid = true;
            block.tag = tag;
            if (replacementPolicy == "LRU") {
                lruList.push_front(tag);
                block.lruIt = lruList.begin();
            }
            return;
        }
    }

    // All blocks full -> replace
    if (replacementPolicy == "LRU" && !lruList.empty()) {
        unsigned int evictTag = lruList.back();
        lruList.pop_back();

        for (auto& block : set) {
            if (block.tag == evictTag) {
                block.tag = tag;
                lruList.push_front(tag);
                block.lruIt = lruList.begin();
                return;
            }
        }
    }
}

void Cache::printStats() const {
    std::cout << "Hits: " << hits << "\n";
    std::cout << "Misses: " << misses << "\n";
    std::cout << "Hit Rate: " << (double)hits / (hits + misses) * 100 << "%\n";
}