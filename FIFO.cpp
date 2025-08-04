#include "FIFO.h"
#include <bits/stdc++.h>
#include <string>
using namespace std;

FIFO::FIFO(int frames) {}
string FIFO::getName() const {
    return "FIFO";
}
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
