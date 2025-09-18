#include <iostream>
#include "DigitalWalletQt.h"
#include "User.h"
#include <stack>
#include <string>
#include <unordered_map>
#include "Transaction.h"  //function getDate(); to save the user's transaction date/time
#include<list>
#include <QDate>

// declared external -> i.e. already created elsewhere, and won't create a new one.
extern unordered_map<string, user> User_database;
extern stack<Transaction> currentTrans;

//Constructors 
user::user() {}

user::user(string uname) {
	uname = name;
	permissions = false;
}

user::user(string usrname, string pass, string _name, QDate dob) {    // constructor will be changed after fixing map adding users issue

	username = usrname;
	name = _name;
	password = pass;
	balance = 100;
	permissions = false;
	isSuspended = false;
	birthDate = dob;

}

user::user(string usrname, string pass, string _name) {

	username = usrname;
	name = _name;
	password = pass;
	balance = 100;
	permissions = false;
	isSuspended = false;
}

//Methods

float user::viewbal() {
	return this->balance;
}

string user::sendcash(string sendtoUser, float amount) {

	if (CurrentUser == sendtoUser) {
		return "Transaction failed: Cannot send money to yourself.";
	}

	auto it = User_database.find(sendtoUser);
	if (it == User_database.end()) {
		return "Transaction failed: User not found.";
	}

	if (amount <= 0) {
		return "Transaction failed: Amount must be greater than zero.";
	}

	if (this->balance < amount) {
		return "Transaction failed: Insufficient balance.";
	}

	this->balance -= amount;
	it->second.balance += amount;

	Transaction senderTrans("sent", sendtoUser, amount, getCurrentDate());
	this->trans.push(senderTrans);
	Transaction receiverTrans("received", this->username, amount, getCurrentDate());
	it->second.trans.push(receiverTrans);
	currentTrans.push(senderTrans);

	return "Transaction successful: Sent $" + to_string(amount) + " to " + sendtoUser + ".";
}

stack<Transaction> user::viewhistory(void) const {
	return trans;
}

vector<Transaction>& user::getPendingRequestsRef() {
	return cashRequests;
}

Date user::getCurrentDate() {
	Date currentDate = {};
	time_t now = time(0);
	tm localTime;
	localtime_s(&localTime, &now);
	currentDate.year = localTime.tm_year + 1900;
	currentDate.month = localTime.tm_mon + 1;
	currentDate.day = localTime.tm_mday;
	return currentDate;
}





