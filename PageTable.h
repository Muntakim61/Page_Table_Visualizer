#ifndef PAGETABLE_H
#define PAGETABLE_H
#include <vector>
#include <unordered_map>
#include "ReplacementAlgorithm.h"
using namespace std;

struct PageTableEntry {
    bool present = false;
    bool reference = false;
    bool dirty = false;
    int frame = -1;
};

class PageTable {
public:
    PageTable(int frames, ReplacementAlgorithm* algo);
    bool accessPage(int page);
    void print();

private:
    int totalFrames;
    ReplacementAlgorithm* algorithm;
    unordered_map<int, PageTableEntry> table;
    vector<int> frameUsage;
};

#endif
