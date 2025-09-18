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
#include <QString>

using namespace std;

//--- Hashing Function ---//
QString hashPasswordSimple(const QString& password) {
    QByteArray hash = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
    return hash.toHex();
}

//-----GUI Focused-----//
void DigitalWalletQt::clearSignup_page() {
    ui.signPageErrMsg->setVisible(false);
    ui.Username_Register->clear();
    ui.Password_Register->clear();
    ui.Reenter_Register->clear();
    ui.inputName->clear();
    ui.BirthDate->dateTime();
}

void DigitalWalletQt::clearLogin_page() {
    ui.Username_Login->clear();
    ui.Password_Login->clear();
    ui.LoginErrorMsg->clear();
}

//------Methods------//

// Login 
int bruteCount = 0; // GLOBAL
void DigitalWalletQt::on_btnLogin_clicked()
{
    string username = ui.Username_Login->text().toStdString();
    QString plainPassword = ui.Password_Login->text();
    QString hashedInput = hashPasswordSimple(plainPassword);
    string hashedPassword = hashedInput.toStdString();

    string root = "admin";
    bool flag_admin = false;

    if (username == root && plainPassword.toStdString() == root) {
        auto it_admin = Admin_database.find("admin");
        if (it_admin == Admin_database.end()) {
            Admin_database["admin"] = Admin(root, root, true);
        }

        CurrentUser = root;
        ui.stackedWidget->setCurrentWidget(ui.adminPage);
        ui.adminStackedWidget->setCurrentWidget(ui.Admin);
        ui.AdminWindow->setCurrentWidget(ui.AdminPageOptions);
        flag_admin = true;
    }

    if (!flag_admin) {
        auto it = User_database.find(username);
        if (it != User_database.end()) {
            if (it->second.password == hashedPassword) {
                // Successfully logged in
                clearLogin_page();
                currentBalance = it->second.viewbal();
                currentTrans = it->second.viewhistory();
                ui.DropDown->setItemText(0, QString::fromStdString(username));
                ui.stackedWidget->setCurrentWidget(ui.DashBoard);
                ui.stackedWidget2->setCurrentWidget(ui.OpenUserPage);

                if (it->second.isSuspended) {
                    QMessageBox::warning(this, "Failed", "Account is suspended: Cannot take any actions!");
                }

                CurrentUser = username;
                current = it->second;
            }
            else {
                ui.LoginErrorMsg->setText("Incorrect Password");
                bruteCount++;
                if (bruteCount == 3) {
                    User_database[username].isSuspended = true;
                }
                ui.signPageErrMsg->setVisible(true);
            }
        }
        else {
            ui.LoginErrorMsg->setText("The username you entered doesn't exist!");
            ui.signPageErrMsg->setVisible(true);
        }
    }
}

// Register
void DigitalWalletQt::on_btnRegister_clicked()
{
    string username = ui.Username_Register->text().toStdString();
    QString plainPassword = ui.Password_Register->text();
    QString confirmPassword = ui.Reenter_Register->text();
    string name = ui.inputName->text().toStdString();

    // Regex patterns
    regex usernameRegex("^(?=.*[a-zA-Z])[a-zA-Z0-9]{3,}$");
    regex passwordRegex("^(?=.*[a-zA-Z])(?=.*\\d)(?=.*[!@#$%^&*()])[a-zA-Z\\d!@#$%^&*()]{8,}$");

    for (const auto& pair : DeletedUsers_database) {
        if (pair.second.name == name) {
            ui.signPageErrMsg->setText("Cannot register a BANNED account again!!");
            ui.signPageErrMsg->setVisible(true);
            return;
        }
    }

    if (User_database.find(username) != User_database.end()) {
        ui.signPageErrMsg->setText("This username already exists.");
        ui.signPageErrMsg->setVisible(true);
        return;
    }

    if (!regex_match(username, usernameRegex)) {
        ui.signPageErrMsg->setText("Username must be at least 3 characters including letters.");
        ui.signPageErrMsg->setVisible(true);
        return;
    }

    if (!regex_match(plainPassword.toStdString(), passwordRegex)) {
        ui.signPageErrMsg->setText("Password is not strong enough. 8 characters including letters, numbers and signs are required");
        ui.signPageErrMsg->setVisible(true);
        return;
    }

    if (plainPassword != confirmPassword) {
        ui.signPageErrMsg->setText("Passwords you have entered do not match!");
        ui.signPageErrMsg->setVisible(true);
        return;
    }

    QDate birthDate = ui.BirthDate->date();
    QDate today = QDate::currentDate();
    if (birthDate.addYears(18) > today) {
        ui.signPageErrMsg->setText("You must be at least 18 years old to register.");
        ui.signPageErrMsg->setVisible(true);
        return;
    }

    // Hash password and register user
    string hashedPassword = hashPasswordSimple(plainPassword).toStdString();
    User_database[username] = user(username, hashedPassword, name, birthDate);
    ui.stackedWidget->setCurrentWidget(ui.Login);
}
