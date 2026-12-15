#pragma once
#include <string>
#include <vector>
using std::string;
using std::vector;
class Signstate
{
public:
    string id, selectedISBN;
    int privilege;
    Signstate(string Id,int p)
    {
        id=Id;
        selectedISBN="";
        privilege=p;
    }
    
};
class session
{
private:
    vector<Signstate> signStack;

public:
    int get_privilege();
    void logout();
    void login(string id,int priv);
    string currentUser();
    bool has_selected();
    string selected_isbn();
    bool is_online(string id);
    void select(string isbn);
    void rename_selected(string old,string renew);
    bool is_login();
};
