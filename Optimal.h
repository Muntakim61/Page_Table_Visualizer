#ifndef OPTIMAL_H
#define OPTIMAL_H

#include "ReplacementAlgorithm.h"
#include <vector>
#include <unordered_set>
#include <string>
using namespace std;
class Optimal : public ReplacementAlgorithm
{
public:
    Optimal(int frames,const vector<int>& referenceString);
    void recordAccess(int page)override;
    int chooseVictim()override;
    string getName()const override;
private:
    vector<int> refString;
    int currentIndex=0;
    unordered_set<int> frameSet;
    vector<int> frameList;
    int frameCount;
};

#endif
