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

//Global Variables and Data Structures
string CurrentUser;
unordered_map<string, Admin> Admin_database;
unordered_map<string, user> User_database; 
unordered_map<string, user> DeletedUsers_database;
stack<Transaction> currentTrans;
 
//Constructor
DigitalWalletQt::DigitalWalletQt(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    //Displays Main Menu once program runs
    ui.stackedWidget->setCurrentWidget(ui.MainMenu);

    //Connecting the slot function (signal) to the action implemented 
    connect(ui.DropDown, QOverload<int>::of(&QComboBox::activated),  
        this, &DigitalWalletQt::on_DropDownActivated);
    //Admin DropDown connection
    connect(ui.DropDownAdmin, QOverload<int>::of(&QComboBox::activated),
        this, &DigitalWalletQt::on_DropDownAdminActivated);

   
    //Loading user data from file ONCE AT THE BEGINNING
    loadAllUsers();
}

                          
                      ///////~~~~~~ GUI ONLY ~~~~~~~////////
                      
//DropDown Lists
void DigitalWalletQt::on_DropDownAdminActivated(int index) {

    if (index == 1) {
        // Example: Logout and return to Main Menu
        ui.stackedWidget->setCurrentWidget(ui.MainMenu);
        ui.DropDownAdmin->setCurrentIndex(0);

        // Reset admin-related pages
        ui.adminStackedWidget->setCurrentIndex(0);  // Reset to default
        ui.AdminWindow->setCurrentWidget(ui.AdminPageOptions);  // Reset page options
        clearLogin_page();
    }

}
void DigitalWalletQt::on_DropDownActivated(int index) {
    if (index == 2)
    {
        ui.stackedWidget->setCurrentWidget(ui.MainMenu);
        ui.DropDown->setCurrentIndex(0); // reset dropdown
        
    }
    if (index == 1)
    {
       
        ui.stackedWidget->setCurrentWidget(ui.EditProfilePage);
        ui.DropDown->setCurrentIndex(0);

    }
}

//Cancel and Clear buttons
void DigitalWalletQt::on_CancelEditUser_clicked() {
    ui.EditPasswordforUser->clear();
    ui.EditUsernameForUser->clear();
}
void DigitalWalletQt::on_btnCancelChangePass_clicked()
{
    ui.reenterPassLabel->clear();
    ui.newPassLabel->clear();
}
void DigitalWalletQt::on_btnCancelChangeUser_clicked()
{
    ui.changeUserLabel->clear();
}
void DigitalWalletQt::on_btnRequestClear_clicked() {
    ui.LineRequestAccount->clear();
    ui.LineRequest->clear();
}
void DigitalWalletQt::on_btnSendClear_clicked() {
    ui.LineSent->clear();
    ui.LineSendAccount->clear();

}

//back buttons 
void DigitalWalletQt::on_btnBckDashDrop_clicked()
{
    ui.stackedWidget->setCurrentWidget(ui.DashBoard);
}
void DigitalWalletQt::on_btnViewBckEdit_clicked()
{
    ui.AdminWindow->setCurrentWidget(ui.EditAllAccounts);
}
void DigitalWalletQt::on_btnAddBckEdit_clicked()
{
    ui.AdminWindow->setCurrentWidget(ui.EditAllAccounts);

}
void DigitalWalletQt::on_btnEditBckEdit_clicked()
{
    ui.AdminWindow->setCurrentWidget(ui.EditAllAccounts);

}
void  DigitalWalletQt::on_btnBackToAllUsers_clicked()
{
    ui.AdminWindow->setCurrentWidget(ui.ViewAllUsers);
}
void DigitalWalletQt::on_btnRegBack_clicked()
{
    ui.stackedWidget->setCurrentWidget(ui.MainMenu);
}
void DigitalWalletQt::on_btnLogBack_clicked()
{

    clearSignup_page(); //clear Signup page after moving to another page
    clearLogin_page(); //clear Login page after moving to another page

    ui.stackedWidget->setCurrentWidget(ui.MainMenu);
}


//-----------switching pages------------//
void DigitalWalletQt::on_btnGoToDashb_clicked()
{
    ui.stackedWidget->setCurrentWidget(ui.DashBoard);
}

//Send & request
void DigitalWalletQt::on_btnSendOption_clicked() {
    ui.stackedWidget2->setCurrentWidget(ui.SendPage);
}
void DigitalWalletQt::on_btnRequestOption_clicked() {
    ui.stackedWidget2->setCurrentWidget(ui.RequestPage);
}

//User: Drop down edit profile
void DigitalWalletQt::on_btnChangeUsernameOption_clicked()
{
    ui.EditProfileWidget->setCurrentWidget(ui.changeUsername);
}
void DigitalWalletQt::on_btnChangePassOption_clicked()
{
    ui.EditProfileWidget->setCurrentWidget(ui.changePassword);
}

//Register & login
void DigitalWalletQt::on_btnRegToLog_clicked() {
    ui.stackedWidget->setCurrentWidget(ui.Login);
}
void DigitalWalletQt::on_btnLogToReg_clicked()
{
    clearSignup_page(); //clear Signup page after registration
    clearLogin_page(); //clear Login page to move to another page
    ui.stackedWidget->setCurrentWidget(ui.Register);
}

//Main menu
void DigitalWalletQt::on_btnLoginMain_clicked()
{
    ui.stackedWidget->setCurrentWidget(ui.Login);
}
void DigitalWalletQt::on_btnRegisterMain_clicked()
{
    clearSignup_page(); //clear Signup page after registration
    ui.stackedWidget->setCurrentWidget(ui.Register);
}

//Admin
void DigitalWalletQt::on_btnAdjustBal_clicked()
{
    ui.AdminWindow->setCurrentWidget(ui.AdjustUserBalance);
}
void DigitalWalletQt::on_AddUserForAdmin_clicked() {
    ui.AdminWindow->setCurrentWidget(ui.AddUserPage);
}

//Deconstructor
DigitalWalletQt::~DigitalWalletQt()
{
   saveAllUsers(); //save all user data ONCE AT THE END
}