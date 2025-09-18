#include "Admin.h"
#include <iostream>

using namespace std;

Admin::Admin()
{}

Admin::Admin(string user, string pass) 
{
	username = user;
	password = pass;
	permissions = true;
	root = false;
}

Admin::Admin(string user, string pass, bool rt) 
{
	username = user;
	password = pass;
	permissions = true;
	root = rt;
}

