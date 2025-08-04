#ifndef FIFO_H
#define FIFO_H
#include "ReplacementAlgorithm.h"
#include <queue>
#include <unordered_map>
using namespace std;

class FIFO : public ReplacementAlgorithm {
public:
    FIFO(int frames);
    void recordAccess(int page) override;
    int chooseVictim() override;
    std::string getName() const override;
private:
    queue<int> fifoQueue;
    unordered_map<int, bool> present;
};

#endif
