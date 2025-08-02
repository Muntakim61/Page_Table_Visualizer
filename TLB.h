#ifndef TLB_H
#define TLB_H
#include <list>
#include <unordered_set>
using namespace std;

class TLB {
public:
    TLB(int size);
    bool lookup(int page);
    void insert(int page);

private:
    int capacity;
    list<int> cache;
    unordered_set<int> cacheSet;
};

#endif
