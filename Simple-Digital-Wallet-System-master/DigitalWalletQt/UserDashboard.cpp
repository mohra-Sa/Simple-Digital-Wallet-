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
using namespace std;


void DigitalWalletQt::on_btnBalanceOption_clicked() {

    QString balanceText = QString("$USD %1").arg(currentBalance, 0, 'f', 2);
    ui.labelBalance->setText(balanceText);

    ui.labelBalance->setStyleSheet("font-size: 30px; color: black;font-weight: bold;");
    ui.stackedWidget2->setCurrentWidget(ui.BalancePage);
}

void DigitalWalletQt::on_btnSent_clicked() {

    string sendToUser = ui.LineSendAccount->text().toStdString();
    float amount = ui.LineSent->text().toFloat();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Send",
        "Are you sure you want to send money?",
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (User_database[CurrentUser].isSuspended == false && User_database[sendToUser].isSuspended == false) {
            // Call the sendcash function to process the transaction
            string result = User_database[CurrentUser].sendcash(sendToUser, amount); // currentUser is the currently logged-in

            QMessageBox::information(this, "Transaction Result", QString::fromStdString(result));
            ui.LineSent->clear();
            ui.LineSendAccount->clear();

            //new 
            // Update current user from User_database
            current = User_database[CurrentUser];

            // Update balance label
            currentBalance = current.balance;
            QString balanceText = QString("$USD %1").arg(currentBalance, 0, 'f', 2);
            ui.labelBalance->setText(balanceText);
            ui.labelBalance->setStyleSheet("font-size: 30px; color: black; font-weight: bold;");

            // Update transaction history table if necessary
            currentTrans = current.trans;
            on_btnHistoryOption_clicked(); // Assuming this updates the history table
        }
        else {
            if (User_database[CurrentUser].isSuspended == false) {
                QMessageBox::warning(this, "Failed", "Account is suspended : Cannot take any actions!!");
            }
            else {
                QMessageBox::warning(this, "Failed", "Other Party is suspended : Request cannot go through!!");
            }
            ui.LineSendAccount->clear();
            ui.LineSent->clear();
        }
    }
}

void DigitalWalletQt::on_btnRequested_clicked() {

    string ReqUsername = ui.LineRequestAccount->text().toStdString();
    float ReqAmount = ui.LineRequest->text().toFloat();
    user USER = current;


    if (User_database[CurrentUser].isSuspended == false) {
        if (CurrentUser == ReqUsername) {
            QMessageBox::warning(this, "Failed", "Transaction failed: Cannot request money from yourself.");
        }
        else if (ReqAmount <= 0) {
            QMessageBox::warning(this, "Failed", "Transaction failed: Amount must be greater than zero.");
        }
        else {
            QMessageBox::StandardButton reply;
            reply = QMessageBox::question(this, "Confirm Request",
                "Are you sure you want to request money?",
                QMessageBox::Yes | QMessageBox::No);

            if (reply == QMessageBox::Yes) {
                Date Timestamp = USER.getCurrentDate();
                Transaction TransRequest("Request", ReqUsername, ReqAmount, Timestamp);
                currentTrans.push(TransRequest);

                bool found = false;
                for (auto it = User_database.begin(); it != User_database.end(); it++) {
                    if (ReqUsername == it->first) {
                        found = true;
                        Transaction TransRequested("Requested", CurrentUser, ReqAmount, Timestamp);
                        it->second.cashRequests.push_back(TransRequested);
                        break;
                    }

                }

                if (found == true) {
                    if (User_database[ReqUsername].isSuspended == false) {
                        QMessageBox::information(this, "Success", "Request Sent Successfully!");
                    }
                    else {
                        QMessageBox::warning(this, "Other Party Suspended", "Request Sent Successfully.\n WARNING: Other party cannot take action currently!!");
                    }
                    ui.LineRequestAccount->clear();
                    ui.LineRequest->clear();
                }
                else {
                    currentTrans.pop();
                    QMessageBox::warning(this, "Failed!", "User was not found!");
                    ui.LineRequestAccount->clear();
                    ui.LineRequest->clear();
                }
            }
        }
    }
    else {
        QMessageBox::warning(this, "Failed", "Account is suspended : Cannot take any actions!!");
        ui.LineRequestAccount->clear();
        ui.LineRequest->clear();
    }
}

void DigitalWalletQt::on_btnHistoryOption_clicked() { //stores user current transactions in a 
    ui.TableTransaction->setRowCount(0);  // Clear table first

    stack<Transaction> history = currentTrans;  // Get a copy
    int row = 0;

    while (!history.empty())
    {
        Transaction t = history.top();  // Get latest transaction
        history.pop();  // Remove it after using

        ui.TableTransaction->insertRow(row);

        // Fill Date
        Date d = t.getTimestamp();
        QString dateStr = QString("%1/%2/%3").arg(d.day).arg(d.month).arg(d.year);

        QTableWidgetItem* dateItem = new QTableWidgetItem(dateStr);

        // Fill Type
        QString typeStr = QString::fromStdString(t.getType());
        QTableWidgetItem* typeItem = new QTableWidgetItem(typeStr);

        // Fill Amount
        QString amountStr = QString("$%1").arg(t.getAmount(), 0, 'f', 2);
        QTableWidgetItem* amountItem = new QTableWidgetItem(amountStr);

        // Fill Other Party
        QString partyStr = QString::fromStdString(t.getOtherParty());
        QTableWidgetItem* partyItem = new QTableWidgetItem(partyStr);

        ui.TableTransaction->setItem(row, 0, dateItem);
        ui.TableTransaction->setItem(row, 1, typeItem);
        ui.TableTransaction->setItem(row, 2, amountItem);
        ui.TableTransaction->setItem(row, 3, partyItem);

        row++;
    }
    ui.stackedWidget2->setCurrentWidget(ui.TransactionPage);


}

void DigitalWalletQt::on_btnPendingOption_clicked() {
    ui.tablePendingRequests->setRowCount(0);  // Clear table

    vector<Transaction>& requests = current.cashRequests;  // Ensure it's a non-const reference
    int row = 0;

    while (row < requests.size()) {
        Transaction t = requests[row];

        ui.tablePendingRequests->insertRow(row);

        // Date
        Date d = t.getTimestamp();
        QString dateStr = QString("%1/%2/%3").arg(d.day).arg(d.month).arg(d.year);
        QTableWidgetItem* dateItem = new QTableWidgetItem(dateStr);

        // Sender
        QString senderStr = QString::fromStdString(t.getOtherParty());
        QTableWidgetItem* senderItem = new QTableWidgetItem(senderStr);

        // Amount
        QString amountStr = QString("$%1").arg(t.getAmount(), 0, 'f', 2);
        QTableWidgetItem* amountItem = new QTableWidgetItem(amountStr);

        // Action buttons
        QWidget* actionWidget = new QWidget();
        QPushButton* btnAccept = new QPushButton("Accept");
        QPushButton* btnDecline = new QPushButton("Decline");

        btnAccept->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        btnDecline->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        actionWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        QHBoxLayout* layout = new QHBoxLayout(actionWidget);
        layout->addWidget(btnAccept);
        layout->addWidget(btnDecline);
        layout->setSpacing(5);
        layout->setContentsMargins(2, 2, 2, 2);
        actionWidget->setLayout(layout);

        ui.tablePendingRequests->setItem(row, 0, dateItem);
        ui.tablePendingRequests->setItem(row, 1, senderItem);
        ui.tablePendingRequests->setItem(row, 2, amountItem);
        ui.tablePendingRequests->setCellWidget(row, 3, actionWidget);

        // Force row height and column width
        ui.tablePendingRequests->setRowHeight(row, 40);            // Adjust height
        ui.tablePendingRequests->setColumnWidth(3, 160);           // Adjust column width for buttons

        const int thisRow = row;

        // Optional: Connect logic
        connect(btnAccept, &QPushButton::clicked, [=, &requests]() {
            // Extract and clean amount string (e.g., "$50.00" → 50.00)
            QString cleanAmountStr = amountStr;
            cleanAmountStr.remove('$');
            float amount = cleanAmountStr.toFloat();
            if (User_database[CurrentUser].isSuspended == false) {
                // Convert sender QString to std::string
                string sender = senderStr.toStdString();

                // Call sendcash
                string result = User_database[CurrentUser].sendcash(sender, amount);
                QMessageBox::information(nullptr, "Transaction Result", QString::fromStdString(result));

                //updates transac history
                currentTrans = User_database[CurrentUser].trans;
                on_btnHistoryOption_clicked();
                // Update current balance immediately after sending the money

                currentBalance = User_database[CurrentUser].balance;  // ✅ Use updated balance from source

                // Update balance label immediately
                QString balanceText = QString("$USD %1").arg(currentBalance, 0, 'f', 2);
                ui.labelBalance->setText(balanceText);

                // Update style of the balance label (you can adjust as needed)
                ui.labelBalance->setStyleSheet("font-size: 30px; color: black;font-weight: bold;");

                current.getPendingRequestsRef().erase(current.getPendingRequestsRef().begin() + thisRow);


                // Remove from both table and vector
                ui.tablePendingRequests->removeRow(thisRow);


                // Now force immediate update of the table view
                ui.tablePendingRequests->viewport()->update();   // Redraw viewport
                qApp->processEvents();  // Make sure all updates are processed

                //To  Remove accepted/declined requests in file, not only in-memory vector

                User_database[CurrentUser].cashRequests = current.cashRequests;



            }
            else {
                QMessageBox::warning(this, "Failed", "Account is suspended : Cannot take any actions!!");
            }
            });

        connect(btnDecline, &QPushButton::clicked, [=, &requests]() {
            if (User_database[CurrentUser].isSuspended == false) {
                QMessageBox::information(nullptr, "Request Declined", "The request has been declined.");
                // Remove from both table and vector
                ui.tablePendingRequests->removeRow(thisRow);
                requests.erase(requests.begin() + thisRow);

                //To  Remove accepted/declined requests in file, not only in-memory vector
                User_database[CurrentUser].cashRequests = current.cashRequests;

            }
            else {
                QMessageBox::warning(this, "Failed", "Account is suspended : Cannot take any actions!!");
            }
            });

        row++;
    }

    // After processing the requests, update the cashRequests vector in the current object
    current.cashRequests = requests;  // Make sure current.cashRequests is updated with the modified vector

    // Show the pending requests page
    ui.stackedWidget2->setCurrentWidget(ui.PendingReq);
}

