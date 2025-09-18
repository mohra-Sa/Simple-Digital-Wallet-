#include "DigitalWalletQt.h"
#include <QtWidgets/QApplication>
#include "User.h"
#include <stack>
#include <string>
#include <unordered_map>
#include <Admin.h>
#include <string>

using namespace std;

int main(int argc, char *argv[])
{   

    QApplication a(argc, argv);
    DigitalWalletQt w;
    w.show(
    );
    return a.exec();
}



