 #include "Cache.h"
#include <fstream>
#include <iostream>

int main() {
    int cacheSize = 1024;        // 1 KB
    int blockSize = 32;          // 32 bytes
    int associativity = 2;       // 2-way
    std::string policy = "LRU";  // or "FIFO", "RANDOM"

    Cache cache(cacheSize, blockSize, associativity, policy);

    std::ifstream trace("trace.txt");
    if (!trace) {
        std::cerr << "trace.txt not found!\n";
        return 1;
    }

    std::string line;
    while (std::getline(trace, line)) {
        unsigned int addr = std::stoul(line, nullptr, 16);
        cache.access(addr);
    }

    cache.printStats();
    return 0;
}