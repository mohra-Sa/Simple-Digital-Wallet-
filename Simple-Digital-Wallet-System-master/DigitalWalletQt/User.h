#pragma once
#include <iostream>
#include <string>
#include <unordered_map>
#include <stack>
#include <queue>
#include <vector>
#include "Transaction.h"
#include <list>
#include <QDate>
using namespace std;

extern list<Transaction> allTransactions;

class user {
public:
	string username, password, name ;
	float balance;
	bool permissions;
	bool isSuspended;
	QDate birthDate;

	//Data Structures
	stack<Transaction> trans;
	stack<Transaction> viewhistory(void) const;
	vector<Transaction> cashRequests;
	vector<Transaction>& getPendingRequestsRef();

	//constructors
	user(string, string, string, QDate);
	user(string, string, string);
	user(string);
	user();
	
	//Methods
	string sendcash(string sendtoUser, float amount);
	float viewbal(void); 

	static Date getCurrentDate();
};

