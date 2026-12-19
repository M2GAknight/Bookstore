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
        {
            ans.totin += r.cent;
            ans.numin++;
        }

        else
        {
            ans.totout += r.cent;
            ans.numout++;
        }
    }
    return ans;
}

void Finance::show()
{

    int n = count();
    Total u = recentSums(n);
    __int128 net = u.totin - u.totout;
    __int128 lrl;
    __int128 average_in, average_out;
    if (u.totin != 0)
    {
        lrl = net * 10000 / u.totin;
    }
    else
        lrl = -1;
    if (u.numin != 0)
    {
        average_in = u.totin / u.numin;
    }
    else
        average_in = -1;
    if (u.numout != 0)
    {
        average_out = u.totout / u.numout;
    }
    else
        average_out = -1;
    printf("总收入   : + %s.%02lld\n", s128(u.totin / 100).c_str(), (long long)(u.totin % 100));
    printf("总支出   : -  %s.%02lld\n", s128(u.totout / 100).c_str(), (long long)(u.totout % 100));
    __int128 absnet;
    if(net<0) absnet=-net;
    else absnet=net;
    printf("净利润   : %c  %s.%02lld", net < 0 ? '-' : '+',s128(absnet / 100).c_str(), (long long)(absnet % 100));
    if (u.totin != 0)
    {
        __int128 abslrl = lrl < 0 ? -lrl : lrl;
        if (lrl < 0)
            printf("  (-%s.%02lld%%)\n", s128(abslrl / 100).c_str(), (long long)(abslrl % 100));
        else
            printf("  (%s.%02lld%%)\n", s128(abslrl / 100).c_str(), (long long)(abslrl % 100));
    }
    else
    {
        printf("  (--)\n");
    }
    printf("交易笔数 : %d  (收入 %d / 支出 %d)\n",
           u.numin + u.numout, u.numin, u.numout);
    if (u.numin == 0)
        printf("平均收入 : 还没开张\n");
    else
        printf("平均收入 : +  %s.%02lld\n",
               s128(average_in / 100).c_str(), (long long)(average_in % 100));
    if (u.numout == 0)
        printf("平均支出 : 还在白嫖\n");
    else
        printf("平均支出 : -  %s.%02lld\n",
               s128(average_out / 100).c_str(), (long long)(average_out % 100));
}

void Total::output() const
{
    long long fi = (long long)(totin % 100), fo = (long long)(totout % 100);
    printf("+ %s.%02lld - %s.%02lld\n", s128(totin / 100).c_str(), fi, s128(totout / 100).c_str(), fo);
}
