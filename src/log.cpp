#include "log.h"

Log::Log()
{
    file.open("log.dat", ios::in | ios::out | ios::binary);
    if (!file.is_open())
    {
        file.clear();
        file.open("log.dat", ios::out | ios::binary);
        file.close();
        file.open("log.dat", ios::in | ios::out | ios::binary);
    }
}

void Log::add(LogRecord x)
{
    file.seekp(0, ios::end);
    file.write((const char *)&x, sizeof(LogRecord));
}

vector<LogRecord> Log::readall()
{
    file.clear();
    file.seekg(0, ios::end);
    long long size = (long long)file.tellg();
    int n = (int)(size / (long long)sizeof(LogRecord));
    file.clear();
    file.seekg(0, ios::beg);
    vector<LogRecord> ans;
    for (int i = 1; i <= n; i++)
    {
        LogRecord r;
        file.read((char *)&r, sizeof(r));
        ans.push_back(r);
    }
    return ans;
}

void Log::show()
{
    vector<LogRecord> v = readall();
    if (v.empty())
        printf("暂无日志\n");
    printf("=======操作日志=======\n");
    for (int i = 0; i < v.size(); i++)
    {
        printf("[%3d]  %.*s  %-8s  %.*s", i + 1, (int)sizeof(v[i].actor), v[i].actor, v[i].action, (int)sizeof(v[i].target), v[i].target);
        if (v[i].amount != 0)
            printf("  %s%lld.%02lld", v[i].action[0] == 'b' ? "+" : "-", (long long)(v[i].amount / 100), (long long)(v[i].amount % 100));
        printf("\n");
    }
}

void Log::reportEmployee()
{
    vector<LogRecord> v = readall();
    printf("========== 员工工作情况 ==========\n");
    map<string, vector<int>> g;
    for (int i = 0; i < (int)v.size(); i++)
    {
        if (v[i].priv < 3)
            continue;
        g[v[i].actor].push_back(i);
    }
    if (g.empty())
    {
        printf("暂无操作记录\n");
        return;
    }
    for (auto u : g)
    {
        printf("[ %s ]\n", u.first.c_str());
        for (int k = 0; k < (int)u.second.size(); k++)
        {
            LogRecord r = v[u.second[k]];
            printf("  [%3d] %-8s %.*s", k + 1, r.action, (int)sizeof(r.target), r.target);
            if (r.amount != 0)
                printf("  %s%lld.%02lld", r.action[0] == 'b' ? "+" : "-", (long long)(r.amount / 100), (long long)(r.amount % 100));
            printf("\n");
        }
    }
}
LogRecord::LogRecord(const string a, const string ac, const string t, int p, int n, __int128 amt)
{
    memset(this, 0, sizeof(*this));
    strncpy(actor, a.c_str(), sizeof(actor) - 1);
    strncpy(action, ac.c_str(), sizeof(action) - 1);
    strncpy(target, t.c_str(), sizeof(target) - 1);
    priv = p;
    num = n;
    amount = amt;
}
