#include "Users.h"

Users::Users()
{
    file.open("users.dat", ios::in | ios::out | ios::binary);
    if (!file.is_open())
    {
        file.clear();
        file.open("users.dat", ios::out | ios::binary);
        file.close();
        file.open("users.dat", ios::in | ios::out | ios::binary);
    }
    file.seekg(0, ios::end);
    long long sz = (long long)file.tellg();
    if (sz == 0)
    {
        int u = create("root");
        UserRec r{};
        strncpy(r.id, "root", sizeof(r.id) - 1);
        strncpy(r.passwd, "sjtu", sizeof(r.passwd) - 1);
        r.privilege = 7;
        put(u, r);
    }
}

int Users::create(const char *_id)
{
    file.seekp(0, ios::end);
    long long size = (long long)file.tellp();
    int slot = (int)(size / (long long)sizeof(UserRec));
    UserRec r{};
    strncpy(r.id, _id, sizeof(r.id) - 1);
    file.write((const char *)&r, sizeof(UserRec));
    Record x{};
    strncpy(x.index, _id, sizeof(x.index) - 1);
    x.value = slot;
    id.insert(x);
    return slot;
}

UserRec Users::get(int slot)
{
    UserRec r{};
    file.seekg(slot * sizeof(UserRec), ios::beg);
    file.read((char *)(&r), sizeof(UserRec));
    return r;
}

void Users::put(int slot, UserRec r)
{
    UserRec old = get(slot);
    if (strcmp(old.id, r.id) != 0 && old.id[0] != '\0')
    {
        Record x{};
        strncpy(x.index, old.id, sizeof(x.index) - 1);
        x.value = slot;
        id.erase(x);
    }

    file.seekp(slot * sizeof(UserRec), ios::beg);
    file.write((char *)(&r), sizeof(UserRec));
    if (strcmp(old.id, r.id) != 0 && r.id[0] != '\0')
    {
        Record x{};
        strncpy(x.index, r.id, sizeof(x.index) - 1);
        x.value = slot;
        id.insert(x);
    }
}

bool Users::has(const char *_isbn)
{
    return !id.find(_isbn).empty();
}

int Users::slotof(const char *_isbn)
{
    vector<int> v = id.find(_isbn);
    return v.empty() ? -1 : v[0];
}

vector<UserRec> Users::query(const char *v)
{
    vector<int> slots = id.find(v);
    sort(slots.begin(), slots.end());
    slots.erase(unique(slots.begin(), slots.end()), slots.end());
    vector<UserRec> ans;
    for (int i = 0; i < slots.size(); i++)
    {
        UserRec r = get(slots[i]);
        if (r.id[0] == '\0')
            continue;
        ans.push_back(r);
    }
    std::sort(ans.begin(), ans.end(), [](const UserRec &a, const UserRec &b)
              { return strcmp(a.id, b.id) < 0; });
    return ans;
}

bool Users::erase(const char *_id)
{
    vector<int> v = id.find(_id);
    if (v.empty())
        return 0;
    int slot = v[0];
    Record x{};
    strncpy(x.index, _id, sizeof(x.index) - 1);
    x.value = slot;
    id.erase(x);
    return 1;
}
