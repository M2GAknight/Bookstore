#include <iostream>
#include <stack>
#include "command.h"
#include "BlockList.h"
#include "session.h"
#include "Books.h"
#include<set>
using std::set;
using std::cin;
using std::cout;
using std::endl;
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
            else if(com.key=="show")
            {
                if(com.C.empty()) 
                {
                    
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