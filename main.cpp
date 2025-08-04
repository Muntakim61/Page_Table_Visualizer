#include <iostream>
#include <sstream>
#include <vector>
#include <thread>
#include <chrono>
#include <iomanip>
#include "FIFO.h"
#include "LRU.h"
#include "Optimal.h"
#include "PageTable.h"
#include "TLB.h"

using namespace std;

int main()
{
    int frames,algorithmNumberChoice,tlbSize;
    string refString,algoChoice;

    cout<<"Enter total number of page frames: ";
    cin>>frames;
    cin.ignore();

    cout<<"Enter reference string (space-separated): ";
    getline(cin,refString);

    cout<<"Choose page replacement algorithm.\n\t\t 1.FIFO\n\t\t 2.LRU\n\t\t 3.Optimal\nInput your choice : ";
    cin>>algorithmNumberChoice;
    cin.ignore();

    if(algorithmNumberChoice==1)
        algoChoice="FIFO";
    else if(algorithmNumberChoice==2)
        algoChoice="LRU";
    else if(algorithmNumberChoice==3)
        algoChoice="Optimal";
    else
    {
        cout<<"Invalid Choice. Default algorithm chosen.\n\tChosen algorithm : FIFO\n";
        algoChoice="FIFO";
    }

    cout<<"Enter TLB size (enter 0 to skip): ";
    cin>>tlbSize;
    cin.ignore();

    vector<int> references;
    istringstream iss(refString);
    int ref;
    while (iss >> ref)
        references.push_back(ref);

    ReplacementAlgorithm* algorithm;

    if(algoChoice=="FIFO")
        algorithm=new FIFO(frames);
    else if(algoChoice=="LRU")
    algorithm=new LRU(frames);
    else if(algoChoice=="Optimal")
    algorithm=new Optimal(frames,references);
    else
        algorithm=new FIFO(frames);

    cout<<"\n[DEBUG] Parsed reference count: " << references.size()<< "\n";

    PageTable pt(frames,algorithm);
    TLB tlb(tlbSize);

    int tlbHits=0,pageHits=0,faults=0;

    int step=1;
    for(int va : references)
    {
        int page=va;
        int offset=0;

        cout<<"\n=== Access #" << step++
            << ": Virtual Address=" << va
            << " | Page=" << page
            << " | Offset=" << offset << " ===\n";

        bool pagePresent=pt.isPresent(page);

        if(tlbSize>0 && tlb.lookup(page))
        {
            cout<<"[TLB] Hit\n";
            tlbHits++;

            bool hit=pt.accessPage(page);

            if(hit)
            {
                cout<<"[Page Table] Page Hit.\n";
                pageHits++;
            }
            else
            {
                cout<<"[Page Table] Page Fault! Page " << page << " loaded.\n";
                faults++;
                tlb.insert(page);
            }
        }
        else
        {
            cout<<"[TLB] Miss\n";
            bool hit=pt.accessPage(page);

            if(!hit)
            {
                cout<<"[Page Table] Page Fault! Page " << page << " loaded.\n";
                faults++;
            }
            else
            {
                cout<<"[Page Table] Page Hit.\n";
                pageHits++;
            }

            if(tlbSize>0)
                tlb.insert(page);
        }

        this_thread::sleep_for(chrono::milliseconds(500));
        pt.print();
    }

    pt.printHistoryTable();

    cout<<"\n====================== SUMMARY ======================\n";
    cout<<"Total Accesses: " << references.size()<< "\n";
    cout<<"Page Faults   : " << faults
        << " (" << fixed << setprecision(2)
        << (faults * 100.0 / references.size())<< "%)\n";

    if(tlbSize>0)
    {
        cout<<"TLB Hits      : " << tlbHits
            << " (" << fixed << setprecision(2)
            << (tlbHits * 100.0 / references.size())<< "%)\n";

        cout<<"Page Hits (including TLB Hits): " << pageHits
            << " (" << fixed << setprecision(2)
            << (pageHits * 100.0 / references.size())<< "%)\n";
    }
    else
    {
        cout<<"Page Hits    : " << pageHits
            << " (" << fixed << setprecision(2)
            << (pageHits * 100.0 / references.size())<< "%)\n";
    }

    cout<<"=====================================================\n";

    delete algorithm;
    return 0;
}
