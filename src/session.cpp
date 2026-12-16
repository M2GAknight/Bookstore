#include "session.h"
#include "err.h"
int Session::get_privilege()
{
    if (signStack.empty())
        return 0;
    else
        return signStack.back().privilege;
}

void Session::logout()
{
    if (signStack.empty())
        throw(err("haven't login"));
    signStack.pop_back();
    return;
}

void Session::login(string id, int priv)
{
    signStack.push_back(Signstate(id, priv));
}

string Session::currentUser()
{
    if (signStack.empty())
        throw(err("haven't login"));
    return signStack.back().id;
}

bool Session::has_selected()
{
    if (signStack.empty())
        throw(err("haven't login"));
    if(signStack.back().selectedISBN=="") return 0;
    return 1;
}

string Session::selected_isbn()
{
    if (signStack.empty())
        throw(err("haven't login"));
    if(!has_selected()) throw(err("haven't select"));
    return signStack.back().selectedISBN;
}

bool Session::is_online(string id)
{
    for(auto x:signStack)
    {
        if(x.id==id) return 1;
    }
    return 0;
}

void Session::select(string isbn)
{
    if (signStack.empty())
        throw(err("haven't login"));
    signStack.back().selectedISBN=isbn;
}

void Session::rename_selected(string old, string renew)
{
    for(auto& x:signStack)
    {
        if(x.selectedISBN==old) x.selectedISBN=renew;
    }
}

bool Session::is_login()
{
    return (!signStack.empty());
}
