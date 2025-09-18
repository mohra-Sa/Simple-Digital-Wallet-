#include "Transaction.h"
#include <ctime>
#include <iostream>
using namespace std;

//constructor
Transaction::Transaction(string type, string otherParty, float amount, Date timestamp) {
    this->type = type;
    this->otherParty = otherParty;
    this->amount = amount;
    this->timestamp = timestamp;
}

//getters
string Transaction::getType() const
{ 
    return type; 
}
string Transaction::getOtherParty() const
{ 
    return otherParty; 
}
float Transaction::getAmount()  const
{ 
    return amount; 
}
Date Transaction::getTimestamp() const
{ 
    return timestamp; 
}





