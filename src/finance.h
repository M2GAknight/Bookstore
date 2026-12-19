#pragma once
#include <fstream>
#include "err.h"
#include <cstdio>
using std::fstream;
using std::ios;
class FinanceRecord
{
public:
    __int128 cent;
    long long pd;
    FinanceRecord(__int128 c = 0, long long p = 0)
    {
        cent = c, pd = p;
    }
};
struct Total
{
    __int128 totin, totout;
    int numin,numout;
    void output() const;
};

class Finance
{
private:
    fstream file;

public:
    Finance();
    void add(FinanceRecord x);
    int count();
    Total recentSums(int k);
    void show();
};
