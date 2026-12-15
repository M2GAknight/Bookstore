#include "session.h"
#include "err.h"
int session::get_privilege()
{
    if (signStack.empty())
        return 0;
    else
        return signStack.back().privilege;
}

void session::logout()
{
    if (signStack.empty())
        throw(err("haven't login"));
    signStack.pop_back();
    return;
}

void session::login(string id, int priv)
{
    signStack.push_back(Signstate(id, priv));
}

string session::currentUser()
{
    if (signStack.empty())
        throw(err("haven't login"));
    return signStack.back().id;
}

bool session::has_selected()
{
    if (signStack.empty())
        throw(err("haven't login"));
    if(signStack.back().selectedISBN=="") return 0;
    return 1;
}

string session::selected_isbn()
{
    if (signStack.empty())
        throw(err("haven't login"));
    if(!has_selected()) throw(err("haven't select"));
    return signStack.back().selectedISBN;
}

bool session::is_online(string id)
{
    for(auto x:signStack)
    {
        if(x.id==id) return 1;
    }
    return 0;
}

void session::select(string isbn)
{
    if (signStack.empty())
        throw(err("haven't login"));
    signStack.back().selectedISBN=isbn;
}

void session::rename_selected(string old, string renew)
{
    for(auto& x:signStack)
    {
        if(x.selectedISBN==old) x.selectedISBN=renew;
    }
}

bool session::is_login()
{
    return (!signStack.empty());
}
