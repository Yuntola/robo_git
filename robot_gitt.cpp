#include <iostream>
#include <fstream>
#include <string>
#include <termios.h>
#include <unistd.h>

using namespace std;


char getch_linux() {
    char buf = 0;
    struct termios old = {0};
    tcgetattr(0, &old);
    
    struct termios new_setting = old;
    new_setting.c_lflag &= ~ICANON; 
    new_setting.c_lflag &= ~ECHO;   
    tcsetattr(0, TCSANOW, &new_setting);

    read(0, &buf, 1);

    tcsetattr(0, TCSADRAIN, &old); 
    return buf;
}


string getPasswordMasked() {
    string password = "";
    char ch;

    while (true) {
        ch = getch_linux();

        
        if (ch == '\n' || ch == '\r') {
            break;
        } 
        
        else if (ch == 127 || ch == 8) {
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b" << flush; 
            }
        } 
        
        else {
            password += ch;
            cout << '*' << flush;
        }
    }
    cout << endl;
    return password;
}

int main() {
    string pw, confirmPW, data;

    
    cout << "Please enter your password: ";
    pw = getPasswordMasked();

    
    ofstream writePW("pwdatafile.txt");
    if (!writePW) {
        cout << "Error creating file!" << endl;
        return 1;
    }
    writePW << pw;
    writePW.close();
    cout << "Your password file has successfully created!\n";

    
    cout << "\nEnter password to confirm: ";
    confirmPW = getPasswordMasked();

    
    ifstream readPW("pwdatafile.txt");
    if (readPW.fail()) {
        cout << "\nUnable to open file!\n";
        return 1;
    }

    getline(readPW, data);
    readPW.close();

    
    if (confirmPW == data) {
        cout << "\nAccess Granted!";
        cout << "\nYour password read from file is: " << data << endl;
    } else {
        cout << "\nWrong password! Access Denied." << endl;
    }

    return 0;
}