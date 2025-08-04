#include "LRU.h"
#include <bits/stdc++.h>
#include <string>
using namespace std;

LRU::LRU(int frames) : capacity(frames) {}
string LRU::getName() const {
    return "LRU";
}

void LRU::recordAccess(int page) {
    if (lruMap.find(page) != lruMap.end()) {
        lruList.erase(lruMap[page]);
    }
    lruList.push_front(page);
    lruMap[page] = lruList.begin();
    if ((int)lruList.size() > capacity) {
        int old = lruList.back();
        lruList.pop_back();
        lruMap.erase(old);
    }
}

int LRU::chooseVictim() {
    int victim = lruList.back();
    lruList.pop_back();
    lruMap.erase(victim);
    return victim;
}
