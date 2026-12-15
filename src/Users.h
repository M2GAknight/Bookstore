#pragma once
#include "BlockList.h"
class UserRec
{
public:
    char name[31];
    char id[31];
    char passwd[31];
    int privilege;
};
class Users
{

    fstream file;
    BlockList id{"Users.idx"};

public:
    Users();
    int create(const char *isbn);
    UserRec get(int slot);
    void put(int slot, UserRec r);
    bool has(const char *_isbn);
    int slotof(const char *_isbn);
    vector<UserRec> query(const char *v);
    bool erase(const char* _id);
};