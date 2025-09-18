#pragma once
#include <string>
using namespace std;

struct Date {
    int day;
    int month;
    int year;
};

class Transaction {
private:
    string type; // "send" or "request"
    string otherParty; //the other user that the current user is sending/requesting money to/from.
    float amount;
    Date timestamp;

public:
    //constructor
    Transaction(string type, string otherParty, float amount, Date timestamp);

    //getters
    string getType() const;
    string getOtherParty() const;
    float getAmount() const;
    Date getTimestamp() const;

};


