#ifndef REPLACEMENT_ALGORITHM_H
#define REPLACEMENT_ALGORITHM_H
using namespace std;

class ReplacementAlgorithm {
public:
    virtual void recordAccess(int page) = 0;
    virtual int chooseVictim() = 0;
    virtual ~ReplacementAlgorithm() = default;
};

#endif
