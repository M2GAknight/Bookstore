#ifndef G
#define G
#include <string>
#include <vector>
#include <sstream>
#include"err.h"
using std::string;
using std::vector;
using std::istringstream;
class canshu
{
public:
    string type;
    string s;
    long long i;
    canshu(string t, string x)
    {
        type = t;
        s = x;
        i = 0;
    }
    canshu(string t, int p)
    {
        type = t;
        i = p;
        s = "";
    }
    canshu(string t, long long p)
    {
        type = t;
        i = p;
        s = "";
    }
};
class command
{
public:
    static vector<string> div(string s);
    static int stoi(string s);
    static long long tocent(string s);
    static bool check_yinhao(string v);
    static bool check_id(string v);
    static bool check_name(string v);
    static bool check_xiaoshu(string v);
    string key;
    vector<canshu> C;
    command(string s);
};
#endif
