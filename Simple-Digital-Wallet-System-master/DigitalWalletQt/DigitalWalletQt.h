#pragma once
#include "User.h"
#include <QtWidgets/QMainWindow>
#include "ui_DigitalWalletQt.h"
#include "Transaction.h"
#include <stack>
#include "Admin.h"
using namespace std;

extern string CurrentUser; //global variable
extern stack<Transaction> currentTrans; 
extern unordered_map<string, Admin> Admin_database;
extern unordered_map<string, user> User_database;
extern unordered_map<string, user> DeletedUsers_database;

class DigitalWalletQt : public QMainWindow
{
    Q_OBJECT

public:
    //Constructor
    DigitalWalletQt(QWidget *parent = nullptr);

    //Deconstructor
    ~DigitalWalletQt();

private slots:

    //Main Menu 
    void on_btnRegisterMain_clicked();
    void on_btnLoginMain_clicked();

    //Register Page 
    void on_btnRegister_clicked();
    void on_btnRegToLog_clicked();
    void on_btnRegBack_clicked();

    //Login Page 
    void on_btnLogin_clicked();
    void on_btnLogToReg_clicked();
    void on_btnLogBack_clicked();


    //User Dashboard
    void on_btnBalanceOption_clicked();
    void on_btnHistoryOption_clicked();
    void on_btnSendOption_clicked();
    void on_btnRequestOption_clicked();
    void on_btnPendingOption_clicked();

    //Request Money Page 
    void on_btnRequested_clicked();
    void on_btnRequestClear_clicked();

    //Send Money Page
    void on_btnSent_clicked();
    void on_btnSendClear_clicked();

    //Edit Profile Page
    void on_btnChangeUsernameOption_clicked();
    void on_btnChangePassOption_clicked();
    void on_btnGoToDashb_clicked();

    //Change Username Page 
    void on_btnChangeUser_clicked();
    void on_btnCancelChangeUser_clicked();

    //Change Password Page
    void on_btnChangePass_clicked();
    void on_btnCancelChangePass_clicked();


    //Admin Dashboard
    void on_btnAllUsers_clicked();
    void on_btnAllHistory_clicked();
    void on_btnEditAccounts_clicked();
    void on_btnAdjustBal_clicked();

    //Admin: Add New User 
    void on_ConfirmAddUser_clicked();
    void on_AddUserForAdmin_clicked();
    void on_btnBackToAllUsers_clicked();

    //Admin: Edit UserInfo Page
    void on_ConfirmEditUser_clicked();
    void on_CancelEditUser_clicked();
    void on_btnViewDeletedUsers_clicked();
    void on_btnBckDashDrop_clicked();
    void on_btnViewBckEdit_clicked();
    void on_btnAddBckEdit_clicked();
    void on_btnEditBckEdit_clicked();

    //Admin: Adjust User Balance 
    void on_btnAddBalanceInAdmin_clicked();
    void on_btnDeductBalanceInAdmin_clicked();
     
    //filters
    void on_btnApplyUserFilter_clicked();
    void on_btnApplyTransactionFilter_clicked();

    //DropDown Lists
    void on_DropDownActivated(int index);
    void on_DropDownAdminActivated(int index);

    //GUI Focused 
    void clearSignup_page();
    void clearLogin_page();

private:
    Ui::DigitalWalletQtClass ui;
    float currentBalance;
    user current;
};



