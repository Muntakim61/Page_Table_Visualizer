#ifndef LRU_H
#define LRU_H
#include "ReplacementAlgorithm.h"
#include <list>
#include <unordered_map>
using namespace std;

class LRU : public ReplacementAlgorithm {
public:
    LRU(int frames);
    void recordAccess(int page) override;
    int chooseVictim() override;
    std::string getName() const override;
private:
    list<int> lruList;
    unordered_map<int, list<int>::iterator> lruMap;
    int capacity;
};

#endif
