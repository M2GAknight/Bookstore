#include "finance.h"
Finance::Finance()
{
    file.open("finance.dat", ios::in | ios::out | ios::binary);
    if (!file.is_open())
    {
        file.clear();
        file.open("finance.dat", ios::out | ios::binary);
        file.close();
        file.open("finance.dat", ios::in | ios::out | ios::binary);
    }
}
void Finance::add(FinanceRecord x)
{
    file.seekp(0, ios::end);
    file.write((const char *)&x, sizeof(FinanceRecord));
}

int Finance::count()
{
    file.seekp(0, ios::end);
    long long size = (long long)file.tellp();
    int slot = (int)(size / (long long)sizeof(FinanceRecord));
    return slot;
}

Total Finance::recentSums(int k)
{
    int n = count();
    if (k < 0 || k > n)
        throw err("not ok count");
    Total ans{0, 0};
    if (k == 0)
        return ans;
    file.seekg((long long)(n - k) * sizeof(FinanceRecord), ios::beg);
    for (int i = 1; i <= k; i++)
    {
        FinanceRecord r;
        file.read((char *)&r, sizeof(r));
        if (r.pd == 1)
            ans.totin += r.cent;
        else
            ans.totout += r.cent;
    }
    return ans;
}

void Total::output() const
{
    printf("+ %lld.%02lld - %lld.%02lld\n", totin / 100, totin % 100, totout / 100, totout % 100);
}
