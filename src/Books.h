#pragma once
#include "BlockList.h"
class BookRec
{
public:
    char name[61];
    char isbn[21];
    long long price;
    char keyword[61];
    char author[61];
    long long stock;
};
class Books
{

    fstream file;
    BlockList isbn{"isbn.idx"}, name{"name.idx"}, author{"author.idx"}, kw{"kw.idx"};

public:
    enum Field
    {
        by_isbn,
        by_name,
        by_author,
        by_keyword
    };
    static vector<string> splitkw(const char* s);
    Books();
    int create(const char *isbn);
    BookRec get(int slot);
    void put(int slot, BookRec r);
    bool has(const char *_isbn);
    int slotof(const char *_isbn);
    vector<BookRec> query(Field f, const char *v);
    vector<BookRec> foreach();
};