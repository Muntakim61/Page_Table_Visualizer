#include "Optimal.h"
#include <algorithm>
#include <iostream>
using namespace std;

Optimal::Optimal(int frames,const vector<int>& referenceString)
    : frameCount(frames),refString(referenceString) {}

string Optimal::getName()const
{
    return "Optimal";
}

void Optimal::recordAccess(int page)
{
    currentIndex++;
    if(frameSet.count(page))return;
    if(frameList.size()<frameCount)
    {
        frameSet.insert(page);
        frameList.push_back(page);
    }
    else
    {
        int victim=chooseVictim();
        frameSet.erase(victim);
        for(int i=0; i<frameCount; ++i)
        {
            if(frameList[i]==victim)
            {
                frameList[i]=page;
                break;
            }
        }
        frameSet.insert(page);
    }
}

int Optimal::chooseVictim()
{
    int farthestIndex=-1;
    int victim=-1;

    for(int page : frameList)
    {
        int idx=-1;
        for(int i=currentIndex + 1; i<refString.size(); ++i)
        {
            if(refString[i]==page)
            {
                idx=i;
                break;
            }
        }

        if(idx==-1)
        {
            return page;
        }

        if(idx>farthestIndex)
        {
            farthestIndex=idx;
            victim=page;
        }
    }

    return victim;
}
