#include "Files.h"
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include "User.h" 
using namespace std;

// declared external -> i.e. already created elsewhere (QT.cpp), file will read from there instead of creating a new database. 
extern unordered_map<string, user> User_database;
extern unordered_map<string, user>  DeletedUsers_database;

void  saveAllUsers() {
    ofstream usersFile("users.txt");
    if (!usersFile.is_open()) {
        cout << "Error opening file for saving users!" << endl;
        return;
    }

    usersFile << User_database.size() << endl;
    for (const auto& pair : User_database) {  //iterates over database pairs (username & password) -> "const" to avoid accidental alterations
        const user& u = pair.second;
        usersFile << u.username << endl;
        usersFile << u.password << endl;
        usersFile << u.name << endl;
        usersFile << u.balance << endl;
        usersFile << u.isSuspended << endl;


        stack<Transaction> transCopy = u.trans;
        vector<Transaction> reversedTrans;   //copying a  transaction stack to vector saving them in reverse order (i.e., oldest first).

        while (!transCopy.empty()) {
            reversedTrans.push_back(transCopy.top());
            transCopy.pop();
        }

        usersFile << reversedTrans.size() << endl;
        for (int i = reversedTrans.size() - 1; i >= 0; --i) {
            const Transaction& t = reversedTrans[i];
            usersFile << t.getType() << endl;
            usersFile << t.getOtherParty() << endl;
            usersFile << t.getAmount() << endl;
            Date d = t.getTimestamp();
            usersFile << d.day << " " << d.month << " " << d.year << endl;
        }

        // Save cashRequests vector
        usersFile << u.cashRequests.size() << endl;
        for (const Transaction& t : u.cashRequests) {
            usersFile << t.getType() << endl;
            usersFile << t.getOtherParty() << endl;
            usersFile << t.getAmount() << endl;
            Date d = t.getTimestamp();
            usersFile << d.day << " " << d.month << " " << d.year << endl;
        }

    }
    //deleted users
    usersFile << DeletedUsers_database.size() << endl;
    for (const auto& pair : DeletedUsers_database) {  //iterates over database pairs (username & password) -> "const" to avoid accidental alterations
        const user& u = pair.second;
        usersFile << u.username << endl;
        usersFile << u.name << endl;

    }

    usersFile.close();
}


void  loadAllUsers() {
    ifstream usersFile("users.txt");
    if (!usersFile.is_open()) {
        cout << "No existing users found, starting fresh." << endl;
        return;
    }

    int count;
    usersFile >> count;
    usersFile.ignore(); // consume newline

    for (int i = 0; i < count; i++) {
        string username, password, name;
        float balance;
        bool isSuspended;

        getline(usersFile, username);
        getline(usersFile, password);
        getline(usersFile, name);
        usersFile >> balance;
        usersFile.ignore();
        usersFile >> isSuspended;
        usersFile.ignore();


        user u(username, password, name);
        u.balance = balance;
        u.isSuspended = isSuspended;


        int transCount;
        usersFile >> transCount;
        usersFile.ignore();
        for (int j = 0; j < transCount; j++) {
            string type, otherParty;
            float amount;
            int day, month, year;

            getline(usersFile, type);
            getline(usersFile, otherParty);
            usersFile >> amount;
            usersFile >> day >> month >> year;
            usersFile.ignore();

            Date d{ day, month, year };
            Transaction t(type, otherParty, amount, d);
            u.trans.push(t);
        }

        // Load pending cash requests
        int reqCount;
        usersFile >> reqCount;
        usersFile.ignore();
        for (int j = 0; j < reqCount; j++) {
            string type, otherParty;
            float amount;
            int day, month, year;

            getline(usersFile, type);
            getline(usersFile, otherParty);
            usersFile >> amount;
            usersFile >> day >> month >> year;
            usersFile.ignore();

            Date d{ day, month, year };
            Transaction t(type, otherParty, amount, d);
            u.cashRequests.push_back(t);
        }


        User_database[username] = u;
    }

    int deletedCount;
    usersFile >> deletedCount;
    usersFile.ignore();

    for (int i = 0; i < deletedCount; ++i) {
        string username, name;
        getline(usersFile, username);
        getline(usersFile, name);


        user deletedUser;
        deletedUser.username = username;
        deletedUser.name = name;
        DeletedUsers_database[username] = deletedUser;
    }

    usersFile.close();
}
