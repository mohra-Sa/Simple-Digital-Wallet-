#include "DigitalWalletQt.h"
#include <QMessageBox>
#include <unordered_map>
#include <string>
#include <vector>
#include "User.h"
#include "Files.h"
#include "Transaction.h"
#include <regex>
#include <QDate>
#include <QHBoxLayout>
#include <QCryptographicHash>
using namespace std;

struct TransactionCompare {
    bool operator()(const std::pair<std::string, Transaction>& a,
        const std::pair<std::string, Transaction>& b) const {
        const Date& d1 = a.second.getTimestamp();
        const Date& d2 = b.second.getTimestamp();

        if (d1.year != d2.year) return d1.year < d2.year;
        if (d1.month != d2.month) return d1.month < d2.month;
        return d1.day < d2.day;
    }
};

//All users and all transactions 
void DigitalWalletQt::on_btnAllUsers_clicked()
{
    ui.AdminWindow->setCurrentWidget(ui.ViewAllUsers);


    ui.AllUsersTable->setRowCount(User_database.size());
    ui.AllUsersTable->setColumnCount(4);
    ui.AllUsersTable->setHorizontalHeaderLabels({ "Username", "Balance", "Status", "Transaction History" });

    int row = 0;
    for (auto& pair : User_database) {
        const std::string& username = pair.first;
        const user& usr = pair.second;

        // Username
        ui.AllUsersTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(username)));

        // Balance
        ui.AllUsersTable->setItem(row, 1, new QTableWidgetItem(QString::number(usr.balance)));

        // Status
        QString status = usr.isSuspended ? "Suspended" : "Active";
        ui.AllUsersTable->setItem(row, 2, new QTableWidgetItem(status));

        // View History Button
        QPushButton* viewBtn = new QPushButton("View History");
        ui.AllUsersTable->setCellWidget(row, 3, viewBtn);

        // Connect button to view that specific user's transaction history
        connect(viewBtn, &QPushButton::clicked, this, [=]() 
            {
                if (usr.trans.empty()) {
                    // No transaction history found
                    QMessageBox::warning(this, "Error", "This user has no transaction history.");
                    return;
                }
           
            // Clear old rows
            ui.tableWidget->setRowCount(0);

            stack<Transaction> trans = User_database[username].trans;
            int tRow = 0;
            while (!trans.empty()) 
            {
                Transaction t = trans.top(); 
                trans.pop();

                ui.tableWidget->insertRow(tRow);
                ui.tableWidget->setItem(tRow, 0, new QTableWidgetItem(QString::fromStdString(username)));
                ui.tableWidget->setItem(tRow, 1, new QTableWidgetItem(QString::fromStdString(t.getOtherParty())));
                ui.tableWidget->setItem(tRow, 2, new QTableWidgetItem(QString::number(t.getAmount())));
                QString date = QString::number(t.getTimestamp().day) + "/" +
                    QString::number(t.getTimestamp().month) + "/" +
                    QString::number(t.getTimestamp().year);

                ui.tableWidget->setItem(tRow, 3, new QTableWidgetItem(date));
                tRow++;
            }

            // Switch to history page
            ui.AdminWindow->setCurrentWidget(ui.TransactionHistoryTable);
            });

        row++;
    }
}
void DigitalWalletQt::on_btnAllHistory_clicked()
{
    ui.AdminWindow->setCurrentWidget(ui.AllHistory);

    QTableWidget* table = ui.AllUsersTable_3;
    table->clearContents();
    table->setRowCount(0);

    priority_queue<
        pair<string, Transaction>,
        vector<pair<string, Transaction>>,
        TransactionCompare
    > transactionQueue;

    // Gather all transactions
    for (const auto& userPair : User_database) {
        const string& username = userPair.first;
        std::stack<Transaction> userTrans = userPair.second.viewhistory();

        while (!userTrans.empty()) {
            transactionQueue.push({ username, userTrans.top() });
            userTrans.pop();
        }
    }

    int row = 0;
    while (!transactionQueue.empty()) {
        const auto& [username, t] = transactionQueue.top();

        QString sender, receiver;
        if (t.getType() == "sent") {
            sender = QString::fromStdString(username);
            receiver = QString::fromStdString(t.getOtherParty());
        }
        else {
            sender = QString::fromStdString(t.getOtherParty());
            receiver = QString::fromStdString(username);
        }

        QString dateStr = QString("%1/%2/%3")
            .arg(t.getTimestamp().day)
            .arg(t.getTimestamp().month)
            .arg(t.getTimestamp().year);

        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(sender));
        table->setItem(row, 1, new QTableWidgetItem(receiver));
        table->setItem(row, 2, new QTableWidgetItem(QString("$%1").arg(t.getAmount(), 0, 'f', 2)));
        table->setItem(row, 3, new QTableWidgetItem(dateStr));

        transactionQueue.pop();
        row++;
    }
}

//filters
void DigitalWalletQt::on_btnApplyUserFilter_clicked() {
    QString filter = ui.comboUserFilter->currentText();
    vector<pair<string, user>> users(User_database.begin(), User_database.end());

    if (filter == "Active") {
        users.erase(std::remove_if(users.begin(), users.end(),
            [](const auto& p) { return p.second.isSuspended; }), users.end());
    }
    else if (filter == "Suspended") {
        users.erase(std::remove_if(users.begin(), users.end(),
            [](const auto& p) { return !p.second.isSuspended; }), users.end());
    }
    else if (filter == "Balance: Low to High") {
            sort(users.begin(), users.end(),
            [](const auto& a, const auto& b) { return a.second.balance < b.second.balance; });
    }
    else if (filter == "Balance: High to Low") {
            sort(users.begin(), users.end(),
            [](const auto& a, const auto& b) { return a.second.balance > b.second.balance; });
    }
    ui.AllUsersTable->setRowCount(0);
    int row = 0;
    for (const auto& [username, usr] : users) {
        ui.AllUsersTable->insertRow(row);
        ui.AllUsersTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(username)));
        ui.AllUsersTable->setItem(row, 1, new QTableWidgetItem(QString::number(usr.balance)));
        ui.AllUsersTable->setItem(row, 2, new QTableWidgetItem(usr.isSuspended ? "Suspended" : "Active"));

        QPushButton* viewBtn = new QPushButton("View History");
        ui.AllUsersTable->setCellWidget(row, 3, viewBtn);


        string currentUsername = username;
        user currentUser = usr;


        connect(viewBtn, &QPushButton::clicked, this, [=]() {
            if (usr.trans.empty()) {
                QMessageBox::warning(this, "Error", "This user has no transaction history.");
                return;
            }
            ui.tableWidget->setRowCount(0);
            stack<Transaction> trans = usr.trans;
            int tRow = 0;
            while (!trans.empty()) {
                Transaction t = trans.top(); trans.pop();
                ui.tableWidget->insertRow(tRow);
                ui.tableWidget->setItem(tRow, 0, new QTableWidgetItem(QString::fromStdString(username)));
                ui.tableWidget->setItem(tRow, 1, new QTableWidgetItem(QString::fromStdString(t.getOtherParty())));
                ui.tableWidget->setItem(tRow, 2, new QTableWidgetItem(QString::number(t.getAmount())));
                QString date = QString("%1/%2/%3").arg(t.getTimestamp().day).arg(t.getTimestamp().month).arg(t.getTimestamp().year);
                ui.tableWidget->setItem(tRow, 3, new QTableWidgetItem(date));
                tRow++;
            }

            ui.AdminWindow->setCurrentWidget(ui.TransactionHistoryTable);
            });

        row++;
    }
}
void DigitalWalletQt::on_btnApplyTransactionFilter_clicked() {
    QString filter = ui.comboTransactionFilter->currentText();

    vector<pair<string, Transaction>> transactions;

    // 1. Gather all transactions from every user
    for (const auto& userPair : User_database) {
        const string& username = userPair.first;
        stack<Transaction> transStack = userPair.second.viewhistory();

        while (!transStack.empty()) {
            transactions.emplace_back(username, transStack.top());
            transStack.pop();
        }
    }

    // 2. Apply sorting based on the selected filter
    if (filter == "Amount: Low to High") {
            sort(transactions.begin(), transactions.end(),
            [](const auto& a, const auto& b) {
                return a.second.getAmount() < b.second.getAmount();
            });
    }
    else if (filter == "Amount: High to Low") {
            sort(transactions.begin(), transactions.end(),
            [](const auto& a, const auto& b) {
                return a.second.getAmount() > b.second.getAmount();
            });
    }
    else if (filter == "Date: Oldest First") {
            sort(transactions.begin(), transactions.end(),
            [](const auto& a, const auto& b) {
                const Date& d1 = a.second.getTimestamp();
                const Date& d2 = b.second.getTimestamp();
                if (d1.year != d2.year) return d1.year < d2.year;
                if (d1.month != d2.month) return d1.month < d2.month;
                return d1.day < d2.day;
            });
    }
    else if (filter == "Date: Newest First") {
            sort(transactions.begin(), transactions.end(),
            [](const auto& a, const auto& b) {
                const Date& d1 = a.second.getTimestamp();
                const Date& d2 = b.second.getTimestamp();
                if (d1.year != d2.year) return d1.year > d2.year;
                if (d1.month != d2.month) return d1.month > d2.month;
                return d1.day > d2.day;
            });
    }

    // 3. Display sorted transactions in ui.AllUsersTable_3
    QTableWidget* table = ui.AllUsersTable_3;
    table->clearContents();
    table->setRowCount(0);

    int row = 0;
    for (const auto& [username, t] : transactions) {
        QString sender, receiver;

        if (t.getType() == "sent") {
            sender = QString::fromStdString(username);
            receiver = QString::fromStdString(t.getOtherParty());
        }
        else {
            sender = QString::fromStdString(t.getOtherParty());
            receiver = QString::fromStdString(username);
        }

        QString dateStr = QString("%1/%2/%3")
            .arg(t.getTimestamp().day)
            .arg(t.getTimestamp().month)
            .arg(t.getTimestamp().year);

        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(sender));
        table->setItem(row, 1, new QTableWidgetItem(receiver));
        table->setItem(row, 2, new QTableWidgetItem(QString("$%1").arg(t.getAmount(), 0, 'f', 2)));
        table->setItem(row, 3, new QTableWidgetItem(dateStr));

        row++;
    }

    // 4. Show the correct page
    ui.AdminWindow->setCurrentWidget(ui.AllHistory);
}

//Edit User
string TempName = "";
void DigitalWalletQt::on_btnEditAccounts_clicked()
{
    ui.AdminWindow->setCurrentWidget(ui.EditAllAccounts);

    ui.editUsersTable->setRowCount(User_database.size());
    ui.editUsersTable->setColumnCount(4);
    ui.editUsersTable->setHorizontalHeaderLabels({ "User", "", "", "" });

    int row = 0;
    for (auto& pair : User_database) {
        const std::string& username = pair.first;
        const user& usr = pair.second;

        // Username
        ui.editUsersTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(username)));


        // edit Button
        QPushButton* editBtn = new QPushButton("Edit");
        ui.editUsersTable->setCellWidget(row, 1, editBtn);

        // Connect button to view that specific user's transaction history
        connect(editBtn, &QPushButton::clicked, this, [=]()
            {
                ui.AdminWindow->setCurrentWidget(ui.EditUserPage);
                TempName = User_database[username].username;
            });

        // suspend Button
        QPushButton* suspendBtn = new QPushButton(
            User_database[username].isSuspended ? "Activate" : "Suspend"
        );
        ui.editUsersTable->setCellWidget(row, 2, suspendBtn);

        // Connect button to view that specific user's transaction history
        connect(suspendBtn, &QPushButton::clicked, this, [=, &username]()
            {
                if (User_database[username].isSuspended == false) {
                    User_database[username].isSuspended = true;
                    suspendBtn->setText("Activate");

                }
                else if (User_database[username].isSuspended == true) {

                    User_database[username].isSuspended = false;
                    suspendBtn->setText("Suspend");

                }

            });

        // delete Button
        QPushButton* deleteBtn = new QPushButton("Delete");
        ui.editUsersTable->setCellWidget(row, 3, deleteBtn);

        // Connect button to view that specific user's transaction history
        connect(deleteBtn, &QPushButton::clicked, this, [=]()
            {
                QMessageBox::StandardButton reply;
                reply = QMessageBox::question(this, "Confirm Deletion",
                    "Are you sure you want to delete this user account?",
                    QMessageBox::Yes | QMessageBox::No);

                if (reply == QMessageBox::Yes) {

                    auto it = User_database.find(username);
                    if (it != User_database.end()) {
                        DeletedUsers_database[username] = it->second;  // Copy to deleted database
                        User_database.erase(it);    // Remove from main database
                    }

                    on_btnEditAccounts_clicked();

                }
                else {
                    return;
                }
            });

        row++;
    }

}
void DigitalWalletQt::on_ConfirmAddUser_clicked() {

    string Newname = ui.AddNameNewUser->text().toStdString();
    string Newusername = ui.AddUsernameNewUser->text().toStdString();
    string Newpassword = ui.AddPassNewUser->text().toStdString();

    auto it = User_database.end();
    if (Newname.empty()||Newusername.empty()||Newpassword.empty())
    {
        QMessageBox::warning(this, "Fail", QString::fromStdString("Please fill out all fields!"));
    }

    if (User_database.find(Newusername) != it)// Username already exists case
    {
        ui.AddUserErrMsg->setText("This username already exists");
        ui.AddUserErrMsg->setVisible(true);
    }
    else {
        // Regex patterns
        regex usernameRegex("^(?=.*[a-zA-Z])[a-zA-Z0-9]{3,}$"); // At least 3 chars, must include a letter
        regex passwordRegex("^(?=.*[a-zA-Z])(?=.*\\d)(?=.*[!@#$%^&*()])[a-zA-Z\\d!@#$%^&*()]{8,}$");
        // At least 8 chars, includes at least one letter, one digit, one special char from allowed set


        // Validate username format
        if (!regex_match(Newusername, usernameRegex)) {
            ui.AddUserErrMsg->setText("Username must be at least 3 characters including letters.");
            ui.AddUserErrMsg->setVisible(true);
            return;
        }

        // Validate password format
        if (!regex_match(Newpassword, passwordRegex)) {
            ui.AddPassErrMsg->setText("Password is not strong enough. 8 characters including letters, numbers and signs are required");
            ui.AddPassErrMsg->setVisible(true);
            return;
        }

        // Hash password using SHA-256
        QByteArray passwordByteArray = QByteArray::fromStdString(Newpassword);
        QByteArray hashedPassword = QCryptographicHash::hash(passwordByteArray, QCryptographicHash::Sha256);
        std::string hashedPasswordHex = hashedPassword.toHex().toStdString();


        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Confirm Add",
            "Are you sure you want to add user?",
            QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            User_database[Newusername] = user(Newusername, hashedPasswordHex, Newname);
            QMessageBox::information(this, "Success", QString::fromStdString("Successfully added new user"));
            ui.AddUsernameNewUser->clear();
            ui.AddPassNewUser->clear();
            ui.AddPassNewUser->clear();
            ui.AddNameNewUser->clear();
        }
    }
}
void  DigitalWalletQt::on_ConfirmEditUser_clicked() {
    string NewUsername = ui.EditUsernameForUser->text().toStdString();
    string Newpassword = ui.EditPasswordforUser->text().toStdString();
    
    if (TempName == NewUsername) {
        QMessageBox::warning(this, " Error!!! ", " This is the same username");
        return;
    }

    if (NewUsername.empty()&& Newpassword.empty())
    {
        QMessageBox::warning(this, "Invalid Input", "Input fields are empty!");
        return;
    }

    if (NewUsername.empty())
    {
        QMessageBox::warning(this, "Invalid Input", "Username cannot be empty.");
        return;
    }

    if (Newpassword.empty())
    {
        QMessageBox::warning(this, "Invalid Input", "Password cannot be empty.");
        return;
    }

    if (User_database.find(NewUsername) != User_database.end())
    {
        QMessageBox::warning(this, "Username Exists", "This username is already taken. Please choose another.");
        return;
    }

    if (User_database.find(TempName) != User_database.end())
    {
        // Regex patterns
        regex usernameRegex("^(?=.*[a-zA-Z])[a-zA-Z0-9]{3,}$"); // At least 3 chars, must include a letter
        regex passwordRegex("^(?=.*[a-zA-Z])(?=.*\\d)(?=.*[!@#$%^&*()])[a-zA-Z\\d!@#$%^&*()]{8,}$");
        // At least 8 chars, includes at least one letter, one digit, one special char from allowed set


        // Validate username format
        if (!regex_match(NewUsername, usernameRegex)) {
            ui.EditUserErrMsg->setText("Username must be at least 3 characters including letters.");
            ui.EditUserErrMsg->setVisible(true);
            return;
        }

        // Validate password format
        if (!regex_match(Newpassword, passwordRegex)) {
            ui.EditPassErrMsg->setText("Password is not strong enough. 8 characters including letters, numbers and signs are required");
            ui.EditPassErrMsg->setVisible(true);
            return;
        }

        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Confirm Edit",
            "Are you sure you want to edit user?",
            QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {

            QByteArray hashed = QCryptographicHash::hash(QString::fromStdString(Newpassword).toUtf8(), QCryptographicHash::Sha256);
            std::string hashedPasswordStd = hashed.toHex().toStdString();

            // First, update the username field
            User_database[TempName].username = NewUsername;
            User_database[TempName].password = hashedPasswordStd;
            // Then move data to new username key and erase the old one
            User_database[NewUsername] = User_database[TempName];
            User_database.erase(TempName);

            // Update the CurrentUser variable
            TempName = NewUsername;

            //  Update UI (dropdown profile name)
            QString username_of_account = QString::fromStdString(NewUsername);
            ui.DropDown->setItemText(0, username_of_account);



            QMessageBox::information(this, "Success", "Info successfully updated.");
            ui.EditPasswordforUser->clear();
            ui.EditUsernameForUser->clear();
            on_btnEditAccounts_clicked();
        }
    }
    else
    {
        QMessageBox::critical(this, "Error", "Current user not found in database.");
    }

}
void DigitalWalletQt::on_btnViewDeletedUsers_clicked()
{
    ui.AdminWindow->setCurrentWidget(ui.deletedUsersPage);

    ui.deletedUsersTable->setRowCount(DeletedUsers_database.size());
    ui.deletedUsersTable->setColumnCount(2);
    ui.deletedUsersTable->setHorizontalHeaderLabels({ "Username", "Full Name" });
    ui.deletedUsersTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);


    int row = 0;
    for (auto& pair : DeletedUsers_database) {
        const std::string& username = pair.first;
        const user& usr = pair.second;

        // Username
        ui.deletedUsersTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(username)));
        ui.deletedUsersTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(usr.name)));
        row++;

    }
}

//Adjust User Balance 
void DigitalWalletQt::on_btnAddBalanceInAdmin_clicked() {

    string username = ui.LineUsernameEditAdmin->text().toStdString();
    float amount = ui.LineEditAmountAdmin->text().toFloat();

    if (username.empty() && (amount == NULL)) //considers 0 as NULL
    {
        QMessageBox::warning(this, "Invalid Input", "Input fields are empty!");
        ui.LineUsernameEditAdmin->clear();
        ui.LineEditAmountAdmin->clear();
        return;
    }

    if (username.empty())
    {
        QMessageBox::warning(this, "Invalid Input", "Username cannot be empty.");
        ui.LineUsernameEditAdmin->clear();
        ui.LineEditAmountAdmin->clear();
        return;
    }

    if (amount == NULL)
    {
        QMessageBox::warning(this, "Invalid Input", "Please, specify the amount.");
        ui.LineUsernameEditAdmin->clear();
        ui.LineEditAmountAdmin->clear();
        return;
    }

    if (User_database.find(username) == User_database.end())
    {
        QMessageBox::warning(this, "Username Doesn't Exists", "This username doesn't exist. Please choose another.");
        ui.LineUsernameEditAdmin->clear();
        ui.LineEditAmountAdmin->clear();
        return;
    }

    if (amount < 0)
    {
        QMessageBox::warning(this, "Invalid Input", "Amount cannot be negative");
        ui.LineUsernameEditAdmin->clear();
        ui.LineEditAmountAdmin->clear();
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Add Balance",
        "Are you sure you want to Add money?",
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        User_database[username].balance += amount;
        QMessageBox::information(this, "Success", QString::fromStdString("Successfully Added amount"));
        ui.LineUsernameEditAdmin->clear();
        ui.LineEditAmountAdmin->clear();
    }

}
void DigitalWalletQt::on_btnDeductBalanceInAdmin_clicked() {

    string username = ui.LineUsernameEditAdmin->text().toStdString();
    float amount = ui.LineEditAmountAdmin->text().toFloat();

    if (username.empty() && (amount == NULL)) //considers 0 as NULL
    {
        QMessageBox::warning(this, "Invalid Input", "Input fields are empty!");
        ui.LineUsernameEditAdmin->clear();
        ui.LineEditAmountAdmin->clear();
        return;
    }

    if (username.empty())
    {
        QMessageBox::warning(this, "Invalid Input", "Username cannot be empty.");
        ui.LineUsernameEditAdmin->clear();
        ui.LineEditAmountAdmin->clear();
        return;
    }

    if (amount == NULL)
    {
        QMessageBox::warning(this, "Invalid Input", "Please, specify the amount.");
        ui.LineUsernameEditAdmin->clear();
        ui.LineEditAmountAdmin->clear();
        return;
    }

    if (User_database.find(username) == User_database.end())
    {
        QMessageBox::warning(this, "Username Doesn't Exists", "This username doesn't exist. Please choose another.");
        ui.LineUsernameEditAdmin->clear();
        ui.LineEditAmountAdmin->clear();
        return;
    }

    if (amount < 0)
    {
        QMessageBox::information(this, "Success", QString::fromStdString("Amount Cannot be negative"));
        ui.LineUsernameEditAdmin->clear();
        ui.LineEditAmountAdmin->clear();
        return;
    }

    if (amount <= User_database[username].balance) {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Confirm Deduct Balance",
            "Are you sure you want to deduct money?",
            QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            User_database[username].balance -= amount;
            QMessageBox::information(this, "Success", QString::fromStdString("Successfully deducted amount"));

        }
    }
    else {
        QMessageBox::warning(this, "Invalid Input", "User doesn't have enough money to deduct from.");
        ui.LineUsernameEditAdmin->clear();
        ui.LineEditAmountAdmin->clear();
        return;
    }

    ui.LineUsernameEditAdmin->clear();
    ui.LineEditAmountAdmin->clear();
}

