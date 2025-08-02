// PageTable.cpp
#include "PageTable.h"
#include <iostream>
#include <iomanip>

using namespace std;

void printFrameList(const vector<int>& frameUsage) {
    cout << "Current Frames: ";
    for (int p : frameUsage) {
        cout << "[" << p << "] ";
    }
    cout << endl;
}

PageTable::PageTable(int frames, ReplacementAlgorithm* algo)
    : totalFrames(frames), algorithm(algo) {}

bool PageTable::accessPage(int page) {
    auto& entry = table[page];
    if (entry.present) {
        entry.reference = true;
        algorithm->recordAccess(page);
        return true;
    }

    if ((int)frameUsage.size() < totalFrames) {
        entry.present = true;
        entry.frame = (int)frameUsage.size();
        frameUsage.push_back(page);
    } else {
        int victim = algorithm->chooseVictim();
        table[victim].present = false;
        entry.frame = table[victim].frame;
        entry.present = true;
        frameUsage[entry.frame] = page;
    }
    algorithm->recordAccess(page);
    return false;
}

void PageTable::print() {
    cout << "\n+------------------------------ Page Table ------------------------------+\n";
    cout << "| " << setw(8) << "Page"
              << " | " << setw(8) << "Frame"
              << " | " << setw(9) << "Present"
              << " | " << setw(6) << "Ref"
              << " | " << setw(6) << "Dirty"
              << " |\n";
    cout << "+----------+----------+-----------+--------+--------+\n";

    for (const auto& [page, entry] : table) {
        if (entry.present) {
            cout << "| " << setw(8) << page
                      << " | " << setw(8) << entry.frame
                      << " | " << setw(9) << (entry.present ? "Yes" : "No")
                      << " | " << setw(6) << (entry.reference ? "Yes" : "No")
                      << " | " << setw(6) << (entry.dirty ? "Yes" : "No")
                      << " |\n";
        }
    }
    cout << "+-----------------------------------------------------------------------+\n";

    cout << "\nFrames: ";
    for (int i = 0; i < (int)frameUsage.size(); ++i) {
        cout << "[F" << i << ":P" << frameUsage[i] << "] ";
    }
    cout << "\n-----------------------------------------------------------------------\n";
}
