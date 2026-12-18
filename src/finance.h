#pragma once
#include <fstream>
#include "err.h"
#include <cstdio>
using std::fstream;
using std::ios;
class FinanceRecord
{
public:
    long long cent;
    long long pd;
    FinanceRecord(long long c = 0, long long p = 0)
    {
        cent = c, pd = p;
    }
};
struct Total
{
    long long totin, totout;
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
};
