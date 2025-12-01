#ifndef CACHE_H
#define CACHE_H

#include <vector>
#include <unordered_map>
#include <list>
#include <iostream>

class Cache {
public:
    Cache(int sizeBytes, int blockSizeBytes, int assoc, const std::string& policy);
    bool access(unsigned int address);

    void printStats() const;

private:
    int sizeBytes;
    int blockSizeBytes;
    int assoc;
    int numSets;
    std::string replacementPolicy;

    struct Block {
        unsigned int tag;
        bool valid;
        bool dirty;
        std::list<unsigned int>::iterator lruIt; // for LRU
    };

    std::vector<std::vector<Block>> sets;
    std::vector<std::list<unsigned int>> lruLists;

    unsigned int hits = 0;
    unsigned int misses = 0;

    unsigned int getTag(unsigned int addr) const;
    unsigned int getIndex(unsigned int addr) const;
    void handleMiss(unsigned int addr, unsigned int index, unsigned int tag);
};

#endif