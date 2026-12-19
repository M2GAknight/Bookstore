#include <iostream>
#include <stack>
#include "command.h"
#include "BlockList.h"
#include "session.h"
#include "Books.h"
#include "Users.h"
#include "finance.h"
#include "log.h"
#include <set>
using std::cin;
using std::cout;
using std::endl;
using std::set;
int main()
{
    string line;
    Books books;
    Users users;
    Session session;
    Finance finance;
    Log logs;
    int c; // 这里用int是因为cin>>char没法读空白和EOF
    while (1)
    {
        c = cin.get();
        if (c != EOF && c != '\n' && c != '\r')
        {
            line.push_back((char)c);
            continue;
        }

        if (!line.empty())
        {
            try
            {
                command com(line);
                string actor;
                if (session.is_login())
                    actor = session.currentUser();
                else
                    actor = "-";
                int priv = session.get_privilege();
                if (com.key == "select")
                {
                    if (session.get_privilege() < 3)
                        throw err("privilege too low");
                    string s = com.C[0].s;
                    if (!books.has(s.c_str()))
                    {
                        books.create(s.c_str());
                    }
                    session.select(s);
                    logs.add(LogRecord(actor, "select", s, priv, 0, 0));
                }
                else if (com.key == "modify")
                {
                    if (session.get_privilege() < 3)
                        throw err("privilege too low");
                    string oldIsbn = session.selected_isbn();
                    int slot = books.slotof(oldIsbn.c_str());
                    BookRec r = books.get(slot);
                    for (auto u : com.C)
                    {
                        if (u.type == "BookName")
                        {
                            string t = u.s;
                            if (t.size() >= 61)
                                throw err("too long");
                            if (t.empty())
                                throw err("zerolength");
                            strncpy(r.name, t.c_str(), sizeof(r.name) - 1);
                        }
                        else if (u.type == "Author")
                        {
                            string t = u.s;
                            if (t.size() >= 61)
                                throw err("too long");
                            if (t.empty())
                                throw err("zerolength");
                            strncpy(r.author, t.c_str(), sizeof(r.author) - 1);
                        }
                        else if (u.type == "Keyword")
                        {
                            string t = u.s;
                            set<string> seen;
                            for (auto &w : Books::splitkw(t.c_str()))
                                if (w.empty() || !seen.insert(w).second)
                                    throw err("chongfu keyword");
                            if (t.size() >= 61)
                                throw err("too long");
                            if (t.empty())
                                throw err("zerolength");
                            strncpy(r.keyword, t.c_str(), sizeof(r.keyword) - 1);
                        }
                        else if (u.type == "ISBN")
                        {
                            string t = u.s;
                            if (books.has(t.c_str()))
                                throw err("already used that isbn");
                            if (t.size() >= 21)
                                throw err("too long");
                            if (t.empty())
                                throw err("zerolength");
                            if (t == r.isbn)
                                throw err("same isbn");
                            strncpy(r.isbn, t.c_str(), sizeof(r.isbn) - 1);
                        }
                        else
                        {
                            r.price = u.i;
                        }
                    }
                    books.put(slot, r);
                    session.rename_selected(oldIsbn, r.isbn);
                    logs.add(LogRecord(actor, "modify", r.isbn, priv, 0, 0));
                }
                else if (com.key == "show")
                {
                    if (session.get_privilege() < 1)
                        throw err("denied");
                    if (com.C.empty())
                    {
                        vector<BookRec> u = books.foreach ();
                        for (int i = 0; i < u.size(); i++)
                        {
                            printf("%s\t%s\t%s\t%s\t%lld.%02lld\t%lld\n", u[i].isbn, u[i].name, u[i].author, u[i].keyword, u[i].price / 100, u[i].price % 100, u[i].stock);
                        }
                        if (u.empty())
                            printf("\n");
                    }
                    else
                    {
                        canshu x = com.C[0];
                        if (x.type == "ISBN")
                        {
                            vector<BookRec> u = books.query(Books::by_isbn, x.s.c_str());
                            if (u.empty())
                            {
                                printf("\n");
                            }
                            else
                            {
                                for (int i = 0; i < u.size(); i++)
                                {
                                    printf("%s\t%s\t%s\t%s\t%lld.%02lld\t%lld\n", u[i].isbn, u[i].name, u[i].author, u[i].keyword, u[i].price / 100, u[i].price % 100, u[i].stock);
                                }
                            }
                        }
                        else if (x.type == "BookName")
                        {
                            vector<BookRec> u = books.query(Books::by_name, x.s.c_str());
                            if (u.empty())
                            {
                                printf("\n");
                            }
                            else
                            {
                                for (int i = 0; i < u.size(); i++)
                                {
                                    printf("%s\t%s\t%s\t%s\t%lld.%02lld\t%lld\n", u[i].isbn, u[i].name, u[i].author, u[i].keyword, u[i].price / 100, u[i].price % 100, u[i].stock);
                                }
                            }
                        }
                        else if (x.type == "Author")
                        {
                            vector<BookRec> u = books.query(Books::by_author, x.s.c_str());
                            if (u.empty())
                            {
                                printf("\n");
                            }
                            else
                            {
                                for (int i = 0; i < u.size(); i++)
                                {
                                    printf("%s\t%s\t%s\t%s\t%lld.%02lld\t%lld\n", u[i].isbn, u[i].name, u[i].author, u[i].keyword, u[i].price / 100, u[i].price % 100, u[i].stock);
                                }
                            }
                        }
                        else if (x.type == "Keyword")
                        {
                            vector<BookRec> u = books.query(Books::by_keyword, x.s.c_str());
                            if (u.empty())
                            {
                                printf("\n");
                            }
                            else
                            {
                                for (int i = 0; i < u.size(); i++)
                                {
                                    printf("%s\t%s\t%s\t%s\t%lld.%02lld\t%lld\n", u[i].isbn, u[i].name, u[i].author, u[i].keyword, u[i].price / 100, u[i].price % 100, u[i].stock);
                                }
                            }
                        }
                    }
                }
                else if (com.key == "su")
                {
                    vector<UserRec> u = users.query(com.C[0].s.c_str());
                    if (u.empty())
                        throw err("not found that user!");
                    UserRec q = u[0];
                    if (com.C.size() == 1)
                    {
                        if (q.privilege < session.get_privilege())
                        {
                            session.login(q.id, q.privilege);
                        }
                        else
                            throw err("not enough privilege");
                    }
                    else
                    {
                        if (strcmp(q.passwd, com.C[1].s.c_str()) != 0)
                            throw err("wrong password");
                        else
                            session.login(q.id, q.privilege);
                    }
                    logs.add(LogRecord(actor, "su", q.id, priv, 0, 0));
                }
                else if (com.key == "logout")
                {
                    session.logout();
                    logs.add(LogRecord(actor, "logout", actor, priv, 0, 0));
                }
                else if (com.key == "useradd")
                {
                    if (session.get_privilege() < 3)
                        throw err("nishenmejibie");
                    string _id = com.C[0].s, _password = com.C[1].s, _name = com.C[3].s;
                    int _pri = com.C[2].i;
                    if (session.get_privilege() <= _pri)
                        throw err("nishenmejibie");
                    if (users.has(_id.c_str()))
                        throw err("chongfu id");
                    int slot = users.create(_id.c_str());
                    UserRec r{};
                    strncpy(r.id, _id.c_str(), sizeof(r.id) - 1);
                    strncpy(r.name, _name.c_str(), sizeof(r.name) - 1);
                    strncpy(r.passwd, _password.c_str(), sizeof(r.passwd) - 1);
                    r.privilege = _pri;
                    users.put(slot, r);
                    logs.add(LogRecord(actor, "useradd", _id, priv, 0, 0));
                }
                else if (com.key == "register")
                {
                    string _id = com.C[0].s, _password = com.C[1].s, _name = com.C[2].s;
                    if (users.has(_id.c_str()))
                        throw err("chongfu id");
                    int slot = users.create(_id.c_str());
                    UserRec r{};
                    strncpy(r.id, _id.c_str(), sizeof(r.id) - 1);
                    strncpy(r.name, _name.c_str(), sizeof(r.name) - 1);
                    strncpy(r.passwd, _password.c_str(), sizeof(r.passwd) - 1);
                    r.privilege = 1;
                    users.put(slot, r);
                    logs.add(LogRecord(actor, "register", _id, priv, 0, 0));
                }
                else if (com.key == "passwd")
                {
                    if (session.get_privilege() < 1)
                        throw err("nishenmejibie");
                    vector<UserRec> u = users.query(com.C[0].s.c_str());
                    if (u.empty())
                        throw err("not found that user!");
                    UserRec q = u[0];
                    string _id = com.C[0].s, _password = com.C[1].s, _name = q.name;
                    int slot = users.slotof(_id.c_str());
                    if (com.C.size() == 2)
                    {
                        if (session.get_privilege() == 7)
                        {
                            UserRec r{};
                            strncpy(r.id, _id.c_str(), sizeof(r.id) - 1);
                            strncpy(r.name, _name.c_str(), sizeof(r.name) - 1);
                            strncpy(r.passwd, _password.c_str(), sizeof(r.passwd) - 1);
                            r.privilege = q.privilege;
                            users.put(slot, r);
                        }
                        else
                            throw err("need old password");
                    }
                    else
                    {
                        _password = com.C[2].s;
                        if (strcmp(q.passwd, com.C[1].s.c_str()) != 0)
                            throw err("wrong password");
                        else
                        {
                            UserRec r{};
                            strncpy(r.id, _id.c_str(), sizeof(r.id) - 1);
                            strncpy(r.name, _name.c_str(), sizeof(r.name) - 1);
                            strncpy(r.passwd, _password.c_str(), sizeof(r.passwd) - 1);
                            r.privilege = q.privilege;
                            users.put(slot, r);
                        }
                    }
                    logs.add(LogRecord(actor, "passwd", _id, priv, 0, 0));
                }
                else if (com.key == "delete")
                {
                    if (session.get_privilege() < 7)
                        throw err("nishenmejibie");
                    string u = com.C[0].s;
                    if (!users.has(u.c_str()))
                        throw err("no such user!");
                    if (session.is_online(u))
                        throw err("already online");
                    users.erase(u.c_str());
                    logs.add(LogRecord(actor, "delete", u, priv, 0, 0));
                }
                else if (com.key == "quit" || com.key == "exit")
                    break;
                else if (com.key == "import")
                {
                    if (session.get_privilege() < 3)
                        throw err("nishenmejibie");
                    string nisbn = session.selected_isbn();
                    int num = com.C[0].i;
                    long long cost = com.C[1].i;
                    if (!(num > 0 && cost > 0))
                        throw err("why negetive?");
                    int slot = books.slotof(nisbn.c_str());
                    BookRec r = books.get(slot);
                    r.stock += num;
                    books.put(slot, r);
                    finance.add(FinanceRecord(cost, 0));
                    logs.add(LogRecord(actor, "import", nisbn, priv, num, cost));
                    // TODO:ADD FINANCE jilu;
                }
                else if (com.key == "buy")
                {
                    if (session.get_privilege() < 1)
                        throw err("nishenmejibie");
                    string nisbn = com.C[0].s;
                    long long num = com.C[1].i;
                    if (!(num > 0))
                        throw err("why negetive?");
                    int slot = books.slotof(nisbn.c_str());
                    if (slot == -1)
                        throw err("not has that book!");
                    BookRec r = books.get(slot);
                    long long price = r.price;
                    r.stock -= num;
                    if (r.stock < 0)
                        throw err("not enough book");
                    books.put(slot, r);
                    __int128 totp = (__int128)price * num;
                    long long frac = (long long)(totp % 100);
                    printf("%s.%02lld\n", s128(totp / 100).c_str(), frac);
                    finance.add(FinanceRecord(totp, 1));
                    logs.add(LogRecord(actor, "buy", nisbn, priv, (int)num, totp));
                }
                else if (com.key == "show finance")
                {
                    if (session.get_privilege() < 7)
                        throw err("nishenmejibie");
                    if (com.C.empty())
                    {
                        Total t = finance.recentSums(finance.count());
                        t.output();
                    }
                    else
                    {
                        int k = com.C[0].i;
                        if (k > finance.count())
                            throw err("meinameduojiaoyi");
                        if (k == 0)
                            cout << "\n";
                        else
                        {
                            Total t = finance.recentSums(k);
                            t.output();
                        }
                    }
                }
                else if (com.key == "report")
                {
                    if (session.get_privilege() < 7)
                        throw err("low");
                    if (com.C[0].s == "finance")
                        finance.show();
                    else if (com.C[0].s == "employee")
                        logs.reportEmployee();
                }
                else if (com.key == "log")
                {
                    if (session.get_privilege() < 7)
                        throw err("low");
                    logs.show();
                }
            }
            catch (const err &u)
            {
                cout << "Invalid" << endl;
                std::cerr << u.s << endl;
            }
            line.clear();
        }
        if (c == EOF)
            break;
    }
}