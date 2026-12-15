#include "Books.h"
vector<string> Books::splitkw(const char *s)
{
    string tmp;
    vector<string> ans;
    for (int i = 0; i < strlen(s); i++)
    {
        if (s[i] == '|')
        {
            ans.push_back(tmp);
            tmp.clear();
        }
        else
            tmp = tmp + s[i];
    }
    ans.push_back(tmp);
    return ans;
}
Books::Books()
{
    file.open("books.dat", ios::in | ios::out | ios::binary);
    if (!file.is_open())
    {
        file.clear();
        file.open("books.dat", ios::out | ios::binary);
        file.close();
        file.open("books.dat", ios::in | ios::out | ios::binary);
    }
}

int Books::create(const char *_isbn)
{
    file.seekp(0, ios::end);
    long long size = (long long)file.tellp();
    int slot = (int)(size / (long long)sizeof(BookRec));
    BookRec r{};
    strncpy(r.isbn, _isbn, sizeof(r.isbn) - 1);
    file.write((const char *)&r, sizeof(BookRec));
    Record x{};
    strncpy(x.index, _isbn, sizeof(x.index) - 1);
    x.value = slot;
    isbn.insert(x);
    return slot;
}

BookRec Books::get(int slot)
{
    BookRec r{};
    file.seekg(slot * sizeof(BookRec), ios::beg);
    file.read((char *)(&r), sizeof(BookRec));
    return r;
}

void Books::put(int slot, BookRec r)
{
    BookRec old = get(slot);
    if (strcmp(old.isbn, r.isbn) != 0)
    {
        Record x{};
        strncpy(x.index, old.isbn, sizeof(x.index) - 1);
        x.value = slot;
        isbn.erase(x);
    }
    if (strcmp(old.name, r.name) != 0 && old.name[0] != '\0')
    {
        Record x{};
        strncpy(x.index, old.name, sizeof(x.index) - 1);
        x.value = slot;
        name.erase(x);
    }
    if (strcmp(old.author, r.author) != 0 && old.author[0] != '\0')
    {
        Record x{};
        strncpy(x.index, old.author, sizeof(x.index) - 1);
        x.value = slot;
        author.erase(x);
    }
    if (strcmp(old.keyword, r.keyword) != 0)
    {
        vector<string> ws = splitkw(old.keyword);
        for (int i = 0; i < ws.size(); i++)
        {
            Record x{};
            strncpy(x.index, ws[i].c_str(), sizeof(x.index) - 1);
            x.value = slot;
            kw.erase(x);
        }
    }
    file.seekp(slot * sizeof(BookRec), ios::beg);
    file.write((char *)(&r), sizeof(BookRec));
    if (strcmp(old.isbn, r.isbn) != 0)
    {
        Record x{};
        strncpy(x.index, r.isbn, sizeof(x.index) - 1);
        x.value = slot;
        isbn.insert(x);
    }
    if (strcmp(old.name, r.name) != 0 && r.name[0] != '\0')
    {
        Record x{};
        strncpy(x.index, r.name, sizeof(x.index) - 1);
        x.value = slot;
        name.insert(x);
    }
    if (strcmp(old.author, r.author) != 0 && r.author[0] != '\0')
    {
        Record x{};
        strncpy(x.index, r.author, sizeof(x.index) - 1);
        x.value = slot;
        author.insert(x);
    }
    if (strcmp(old.keyword, r.keyword) != 0)
    {
        vector<string> ws = splitkw(r.keyword);
        for (int i = 0; i < ws.size(); i++)
        {
            Record x{};
            strncpy(x.index, ws[i].c_str(), sizeof(x.index) - 1);
            x.value = slot;
            kw.insert(x);
        }
    }
}

bool Books::has(const char *_isbn)
{
    return !isbn.find(_isbn).empty();
}

int Books::slotof(const char *_isbn)
{
    vector<int> v = isbn.find(_isbn);
    return v.empty() ? -1 : v[0];
}

vector<BookRec> Books::query(Field f, const char *v)
{
    BlockList *p = (f == by_isbn) ? &isbn : (f == by_name) ? &name
                                        : (f == by_author) ? &author
                                                           : &kw;
    vector<int> slots = p->find(v); // 学来的优雅写法
    sort(slots.begin(), slots.end());
    slots.erase(unique(slots.begin(), slots.end()), slots.end());
    vector<BookRec> ans;
    for (int i = 0; i < slots.size(); i++)
    {
        BookRec r = get(slots[i]);
        if (r.isbn[0] == '\0')
            continue;
        ans.push_back(r);
    }
    std::sort(ans.begin(), ans.end(), [](const BookRec &a, const BookRec &b)
              { return strcmp(a.isbn, b.isbn) < 0; });
    return ans;
}

vector<BookRec> Books::foreach()
{
    vector<BookRec> ans;
    file.seekg(0, ios::end);
    long long sz = (long long)file.tellg();
    int n = (int)(sz / (long long)sizeof(BookRec));
    for (int i = 0; i < n;i++) 
    {
        ans.push_back(get(i));
    }
     std::sort(ans.begin(), ans.end(), [](const BookRec &a, const BookRec &b)
              { return strcmp(a.isbn, b.isbn) < 0; });
    return ans;
}
