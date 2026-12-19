#pragma once
#include <fstream>
#include "err.h"
#include <cstdio>
#include <vector>
#include<map>
#include<cstring>
using std::fstream;
using std::ios;
using std::vector;
using std::map;
using std::memset;
using std::strncpy;
class LogRecord
{
public:
    char actor[31];
    char action[16];
    char target[21];
    int priv;
    __int128 amount;
    int num;
    LogRecord()=default;
    LogRecord(const string a,const string ac,const string t="-",int p=0,int n=0,__int128 amt=0);
};

class Log
{
private:
    fstream file;

public:
    Log();
    void add(LogRecord x);
    vector<LogRecord> readall();
    void show();
    void reportEmployee();
};
