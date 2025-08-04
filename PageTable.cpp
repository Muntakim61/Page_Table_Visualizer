// PageTable.cpp
#include "PageTable.h"
#include <iostream>
#include <iomanip>
#include <bits/stdc++.h>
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
    referenceHistory.push_back(page);
    auto& entry = table[page];
    bool hit = entry.present;

    if (hit) {
        entry.reference = true;
        algorithm->recordAccess(page);
        hitOrMissHistory.push_back("Hit");
    } else {
        hitOrMissHistory.push_back("Miss");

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
    }

    // ALWAYS save a snapshot of the current frames for history (on both hit and miss)
    vector<int> snapshot(totalFrames, -1);
    for (int i = 0; i < (int)frameUsage.size(); ++i) {
        snapshot[i] = frameUsage[i];
    }
    frameHistory.push_back(snapshot);

    return hit;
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

void PageTable::printHistoryTable() {
    const int colWidth = 5;

    cout << "\n=== Page Frame History Visualization (" << algorithm->getName() << ") ===\n\n";

    // Page references header
    cout << "Page Reference  :";
    for (int page : referenceHistory)
        cout << setw(colWidth) << page;
    cout << "\n";

    // Separator line (adjust length dynamically)
    cout << string(18 + colWidth * referenceHistory.size(), '-') << "\n";

    // Frame contents row-by-row
    for (int f = 0; f < totalFrames; ++f) {
        cout << "Frame " << setw(2) << f << "         :";
        for (size_t i = 0; i < referenceHistory.size(); ++i) {
            if (i < frameHistory.size() && f < (int)frameHistory[i].size()) {
                int val = frameHistory[i][f];
                if (val == -1)
                    cout << setw(colWidth) << " ";
                else
                    cout << setw(colWidth) << val;
            } else {
                cout << setw(colWidth) << " ";
            }
        }
        cout << "\n";
    }

    // Separator line again
    cout << string(18 + colWidth * referenceHistory.size(), '-') << "\n";

    // Hit/Miss row
    cout << "Result (H/M)    :";
    for (const string& result : hitOrMissHistory)
        cout << setw(colWidth) << result;
    cout << "\n";
}
