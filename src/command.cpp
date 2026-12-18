#include <string>
#include <vector>
#include <sstream>
#include "command.h"
#include "err.h"
using std::string;
using std::vector;
vector<string> command::div(string s)
{
    vector<string> ans;
    string cur;
    bool inQuote = false;
    for (char c : s)
    {
        if (c == '"' && (inQuote || (!cur.empty() && cur.back() == '=')))
        {
            inQuote = !inQuote;
            cur.push_back(c);
        }
        else if (c == ' ' && !inQuote)
        {
            if (!cur.empty())
                ans.push_back(cur);
            cur.clear();
        }
        else
        {
            unsigned char uc = static_cast<unsigned char>(c);
            if (uc < 32 || uc >= 127)
                throw err("whatsthis");
            cur.push_back(c);
        }
    }
    if (!cur.empty())
    {
        ans.push_back(cur);
        cur.clear();
    }
    return ans;
}
int command::stoi(string s) // 将一个正数从字符串模式转为int模式，错误返回-1;
{
    for (int i = 0; i < s.size(); i++)
        if (s[i] > '9' || s[i] < '0')
            throw err("wrong stoi");
    if (s.size() > 10)
        throw err("wrong stoi");
    long long tmp = std::stoll(s);
    if (tmp > 2147483647)
        throw err("num too big");
    return (int)tmp;
}
long long command::tocent(string s)
{
    int pos = -1;
    for (int i = 0; i < s.size(); i++)
    {
        if ((s[i] < '0' || s[i] > '9') && s[i] != '.')
            throw err("wrong tocent");
        if (s[i] == '.')
        {
            if (pos != -1)
                throw err("too many .");
            pos = i;
        }
    }
    if (pos == s.size() - 2 && pos != -1)
        s = s + '0';
    if (s.size() == 0 || (s.size() == 1 && pos != -1))
        throw err("wrong tocent");
    if (pos == -1)
        return std::stoll(s) * 100;
    else
        return std::stoll(s.substr(0, pos)) * 100 + std::stoll(s.substr(pos + 1));
}
bool command::check_yinhao(string v)
{
    if (v.empty())
        throw err("empty");
    if (v.size() > 60)
        throw err("too long");
    if (v.find('"') != string::npos)
    {
        throw err("youyinhao");
    }
    return 1;
}
command::command(string s)
{
    vector<string> tok = div(s);
    if (tok.size() == 0)
    {
        key = "noting";
        return;
    }
    key = tok[0];
    if (key == "quit" || key == "exit" || key == "logout" || key == "log")
    {
        if (tok.size() != 1)
            throw err("too many args in qell");
        return;
    }
    else if (key == "su")
    {
        if (tok.size() <= 1)
            throw err("su too low arg");
        if (tok.size() >= 4)
            throw err("su too much arg");
        C.push_back(canshu("UserID", tok[1]));
        if (tok.size() == 3)
        {
            C.push_back(canshu("Password", tok[2]));
        }
    }
    else if (key == "register")
    {
        if (tok.size() != 4)
            throw err("register num wrong");
        C.push_back(canshu("UserID", tok[1]));
        C.push_back(canshu("Password", tok[2]));
        C.push_back(canshu("Username", tok[3]));
    }
    else if (key == "passwd")
    {
        if (tok.size() < 3)
            throw err("passwd arg too low");
        else if (tok.size() > 4)
            throw err("passwd arg too much");
        C.push_back(canshu("UserID", tok[1]));
        if (tok.size() == 4)
        {
            C.push_back(canshu("CurrentPassword", tok[2]));
            C.push_back(canshu("NewPassword", tok[3]));
        }
        else
            C.push_back(canshu("NewPassword", tok[2]));
    }
    else if (key == "useradd")
    {
        if (tok.size() < 5)
            throw err("useradd arg num wrong");
        C.push_back(canshu("UserID", tok[1]));
        C.push_back(canshu("Password", tok[2]));
        if(tok[3].size()!=1||tok[3][0]>'9'||tok[3][0]<'0') throw err("wrong privilege");
        C.push_back(canshu("Privilege", (int)(tok[3][0] - '0')));
        C.push_back(canshu("Username", tok[4]));
    }
    else if (key == "delete")
    {
        if (tok.size() != 2)
            throw err("delete arg num wrong");
        C.push_back(canshu("UserID", tok[1]));
    }
    else if (key == "show" && ((tok.size() == 1) || (tok[1] != "finance")))
    {
        string check[4] = {"-ISBN=", "-name=", "-author=", "-keyword="};
        string t[4] = {"ISBN", "BookName", "Author", "Keyword"};
        if (tok.size() > 2)
            throw err("show too much arg");
        if (tok.size() == 2)
        {
            for (int i = 0; i <= 3; i++)
            {
                if (tok[1].compare(0, check[i].size(), check[i]) == 0)
                {
                    string v = tok[1].substr(check[i].size());
                    if (i >= 1)
                    {
                        if (v.size() < 2 || v[0] != '\"' || v[v.size() - 1] != '\"')
                            throw err("need yinhao pls in show");
                        v = v.substr(1, v.size() - 2);

                        if (i == 3)
                        {
                            if (v.find('|') != string::npos)
                                throw err("toomany keyword");
                        }
                        check_yinhao(v);
                    }
                    if (i == 0)
                    {
                        if (v.empty() || v.size() > 20)
                            throw err("bad isbn");
                    }
                    C.push_back(canshu(t[i], v));
                    return;
                }
            }
            throw err("dont know what arg mean");
        }
    }
    else if (key == "buy")
    {
        if (tok.size() != 3)
            throw err("buy arg wrong num");
        C.push_back(canshu("ISBN", tok[1]));
        int q = command::stoi(tok[2]);
        if (q == 0)
            throw err("buy quantity error");
        C.push_back(canshu("Quantity", command::stoi(tok[2])));
    }
    else if (key == "select")
    {
        if (tok.size() != 2)
            throw err("select arg num wrong");
        if(tok[1].size()>20) throw err("too long ISBN");
        C.push_back(canshu("ISBN", tok[1]));
    }
    else if (key == "modify")
    {
        string check[5] = {"-ISBN=", "-name=", "-author=", "-keyword=", "-price="};
        string t[5] = {"ISBN", "BookName", "Author", "Keyword", "Price"};
        bool used[5] = {0, 0, 0, 0, 0};
        if (tok.size() == 1)
            throw err("too few args in modify");
        for (int i = 1; i < tok.size(); i++)
        {
            bool pd = 0;
            for (int j = 0; j <= 4; j++)
            {
                if (tok[i].compare(0, check[j].size(), check[j]) == 0)
                {
                    if (used[j])
                    {
                        throw err("chongfu arg in modify");
                    }
                    string v = tok[i].substr(check[j].size());
                    if (j >= 1 && j != 4)
                    {
                        if (v.size() < 2 || v[0] != '\"' || v[v.size() - 1] != '\"')
                            throw err("need yinhao pls in modify");
                        v = v.substr(1, v.size() - 2);
                    }
                    if (j != 0&&j!=4)
                    {
                        check_yinhao(v);
                    }
                    if (j != 4)
                        C.push_back(canshu(t[j], v));
                    else
                        C.push_back(canshu(t[j], tocent(v)));
                    pd = 1;
                    used[j] = 1;
                    break;
                }
            }
            if (!pd)
                throw err("dont know what arg mean");
        }
    }
    else if (key == "import")
    {
        if (tok.size() != 3)
            throw err("wrong import arg num");
        int tmp1 = command::stoi(tok[1]);
        long long tmp2 = command::tocent(tok[2]);
        if (tmp1 == 0)
            throw err("import:no 0 pls");

        C.push_back(canshu("Quantity", tmp1));
        C.push_back(canshu("TotalCost", tmp2));
    }
    else if (key == "show" && tok.size() >= 2)
    {
        key = "show finance";
        if (tok.size() > 3)
            throw err("too many args in showfinance");
        if (tok.size() != 2)
        {
            int tmp = command::stoi(tok[2]);
            C.push_back(canshu("Count", tmp));
        }
    }
    else if (key == "report")
    {
        if (tok.size() != 2)
            throw err("too much args in report");
        if (tok[1] != "finance" && tok[1] != "employee")
            throw err("report what?");
        C.push_back(canshu("object", tok[1]));
    }
    else
        throw(err("reach to the else!"));
}
