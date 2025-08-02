#include "FIFO.h"
using namespace std;

FIFO::FIFO(int frames) {}

void FIFO::recordAccess(int page) {
    if (!present[page]) {
        fifoQueue.push(page);
        present[page] = true;
    }
}

int FIFO::chooseVictim() {
    int victim = fifoQueue.front();
    fifoQueue.pop();
    present[victim] = false;
    return victim;
}
