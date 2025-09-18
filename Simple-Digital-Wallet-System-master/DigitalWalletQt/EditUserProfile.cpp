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


void DigitalWalletQt::on_btnChangeUser_clicked()
{
    QString qNewUsername = ui.changeUserLabel->text();
    string newUsername = qNewUsername.toStdString();
    
        if (newUsername.empty())
        {
            QMessageBox::warning(this, "Invalid Input", "Username cannot be empty.");
            return;
        }

        if (User_database.find(newUsername) != User_database.end())
        {
            QMessageBox::warning(this, "Username Exists", "This username is already taken. Please choose another.");
            return;
        }

        // Regex patterns
        regex usernameRegex("^(?=.*[a-zA-Z])[a-zA-Z0-9]{3,}$"); // At least 3 chars, must include a letter
      

        // Validate username format
        if (!regex_match(newUsername, usernameRegex)) {
            ui.UserEditUserErrMsg->setText("Username must be at least 3 characters including letters.");
            ui.UserEditUserErrMsg->setVisible(true);
            return;
        }

       
        if (User_database.find(CurrentUser) != User_database.end())
        {
            QMessageBox::StandardButton reply;
            reply = QMessageBox::question(this, "Confirm Username Change",
                "Are you sure you want to change your username?",
                QMessageBox::Yes | QMessageBox::No);

            if (reply == QMessageBox::Yes) {
                // First, update the username field
                User_database[CurrentUser].username = newUsername;

                // Then move data to new username key and erase the old one
                User_database[newUsername] = User_database[CurrentUser];
                User_database.erase(CurrentUser);

                // Update the CurrentUser variable
                CurrentUser = newUsername;

                //  Update UI (dropdown profile name)
                QString username_of_account = QString::fromStdString(newUsername);
                ui.DropDown->setItemText(0, username_of_account);



                QMessageBox::information(this, "Success", "Username successfully changed.");
                ui.changeUserLabel->clear();
            }
        }
        else {
            QMessageBox::critical(this, "Error", "Current user not found in database.");
            return;
        }
      
    }
void DigitalWalletQt::on_btnChangePass_clicked()
{
    string enteredCurrentPass = ui.reenterPassLabel->text().toStdString();
    string newPassword = ui.newPassLabel->text().toStdString();

    
        if (enteredCurrentPass.empty() || newPassword.empty())
        {
            QMessageBox::warning(this, "Invalid Input", "Please fill in both fields.");
            return;
        }

        QString hashedEnteredCurrentPass = QCryptographicHash::hash( QString::fromStdString(enteredCurrentPass).toUtf8(), QCryptographicHash::Sha256).toHex();
        QString hashedNewPassword = QCryptographicHash::hash( QString::fromStdString(newPassword).toUtf8(), QCryptographicHash::Sha256).toHex();

        
        // Check if current password matches
        if (QString::fromStdString(User_database[CurrentUser].password) != hashedEnteredCurrentPass)  // casting conversion
        {
            QMessageBox::warning(this, "Incorrect Password", "The current password you entered is incorrect.");
            return;
        }
        // Check if current password matches
        if (QString::fromStdString(User_database[CurrentUser].password) == hashedNewPassword)  // casting conversion
        {
            QMessageBox::warning(this, "Invalid change", "New password cannot be the same as the current password!");
            return;
        }
        // Regex patterns
        regex passwordRegex("^(?=.*[a-zA-Z])(?=.*\\d)(?=.*[!@#$%^&*()])[a-zA-Z\\d!@#$%^&*()]{8,}$");
        // At least 8 chars, includes at least one letter, one digit, one special char from allowed set

        // Validate password format
        if (!regex_match(newPassword, passwordRegex)) {
            ui.UserPassUserErrMsg->setText("Password is not strong enough. 8 characters including letters, numbers and signs are required");
            ui.UserPassUserErrMsg->setVisible(true);
            return;
        }

        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Confirm Password Change",
            "Are you sure you want to change your password?",
            QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
        // Update password in CurrentUser and in the User_database
        User_database[CurrentUser].password = hashedNewPassword.toStdString();
        User_database[CurrentUser].username = CurrentUser;


        QMessageBox::information(this, "Success", "Password has been changed successfully.");

        ui.reenterPassLabel->clear();
        ui.newPassLabel->clear();
    }
}
