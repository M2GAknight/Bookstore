#pragma once
#include <string>
#include<algorithm>
using std::string;
class err
{
public:
    string s;
    err(string t)
    {
        s = t;
    }
};
inline string s128(__int128 v)
{
    if (v == 0)
        return "0";
    string s;
    while (v > 0)
    {
        s.push_back(char('0' + (int)(v % 10)));
        v /= 10;
    }
    std::reverse(s.begin(), s.end());
    return s;
}