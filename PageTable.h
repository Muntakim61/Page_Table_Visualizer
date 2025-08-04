#ifndef PAGETABLE_H
#define PAGETABLE_H
#include <vector>
#include <unordered_map>
#include "ReplacementAlgorithm.h"
#include <bits/stdc++.h>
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
    void printHistoryTable();
    bool isPresent(int pageNumber) {
    return table.find(pageNumber) != table.end() && table[pageNumber].present;
    }



private:
    int totalFrames;
    ReplacementAlgorithm* algorithm;
    unordered_map<int, PageTableEntry> table;
    vector<int> frameUsage;
    vector<int> referenceHistory;      // Stores page references history
    vector<std::vector<int>> frameHistory;  // Stores snapshots of frames over time
    vector<std::string> hitOrMissHistory;
};

#endif
