#include "TLB.h"
using namespace std;

TLB::TLB(int size): capacity(size) {}

bool TLB::lookup(int page)
{
    return cacheSet.find(page)!= cacheSet.end();
}

void TLB::insert(int page)
{
    if(cacheSet.find(page)!= cacheSet.end())
    {
        cache.remove(page);
    }
    else
    {
        if((int)cache.size()>= capacity)
        {
            int old=cache.back();
            cache.pop_back();
            cacheSet.erase(old);
        }
        cacheSet.insert(page);
    }
    cache.push_front(page);
}
