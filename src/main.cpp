#include <iostream>
#include <stack>
#include "command.h"
#include "BlockList.h"
#include "session.h"
#include "Books.h"
#include <set>
using std::cin;
using std::cout;
using std::endl;
using std::set;
int main()
{
    string line;
    Books books;
    session session;
    while (getline(cin, line))
    {
        if (line.size() == 0)
            continue;
        try
        {
            command com(line);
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
                        printf("%s\t%s\t%s\t%s\t%lld.%02lld\t%d\n", u[i].isbn, u[i].name, u[i].author, u[i].keyword, u[i].price / 100, u[i].price % 100, u[i].stock);
                    }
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
                                printf("%s\t%s\t%s\t%s\t%lld.%02lld\t%d\n", u[i].isbn, u[i].name, u[i].author, u[i].keyword, u[i].price / 100, u[i].price % 100, u[i].stock);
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
                                printf("%s\t%s\t%s\t%s\t%lld.%02lld\t%d\n", u[i].isbn, u[i].name, u[i].author, u[i].keyword, u[i].price / 100, u[i].price % 100, u[i].stock);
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
                                printf("%s\t%s\t%s\t%s\t%lld.%02lld\t%d\n", u[i].isbn, u[i].name, u[i].author, u[i].keyword, u[i].price / 100, u[i].price % 100, u[i].stock);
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
                                printf("%s\t%s\t%s\t%s\t%lld.%02lld\t%d\n", u[i].isbn, u[i].name, u[i].author, u[i].keyword, u[i].price / 100, u[i].price % 100, u[i].stock);
                            }
                        }
                    }
                }
            }
        }
        catch (const err &u)
        {
            cout << "Invalid" << endl;
            std::cerr << u.s << endl;
        }
    }
}