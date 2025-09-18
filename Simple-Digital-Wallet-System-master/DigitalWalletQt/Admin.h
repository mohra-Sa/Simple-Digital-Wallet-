#ifndef ADMIN_H   //Fix for the redefined Admin.h error. 
#define ADMIN_H

#include <iostream>
#include <string>
#include<unordered_map>
#include<stack>
#include<list>
#include<queue>
#include "User.h"
#include "Transaction.h"
#include <vector>

using namespace std;

class Admin
{
public:
    string username;
    string password;
    bool permissions;
    bool root;

    Admin();
    Admin(string, string, bool);
    Admin(string, string);
};

#endif // ADMIN_H
