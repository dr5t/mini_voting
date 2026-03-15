#include "utils.h"
#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <thread>
#include <chrono>

using namespace std;

void printTypewriter(const string& text, int delay_ms) {
    for (size_t i = 0; i < text.length(); ++i) {
        if (text[i] == '\033') {
            while (i < text.length() && text[i] != 'm') {
                cout << text[i];
                i++;
            }
            if (i < text.length()) cout << text[i];
        } else {
            cout << text[i] << flush;
            this_thread::sleep_for(chrono::milliseconds(delay_ms));
        }
    }
}

void printGradientTypewriter(const string& text, int r1, int g1, int b1, int r2, int g2, int b2, int delay_ms) {
    if (text.empty()) return;
    
    int length = text.length();
    float rStep = static_cast<float>(r2 - r1) / (length > 1 ? length - 1 : 1);
    float gStep = static_cast<float>(g2 - g1) / (length > 1 ? length - 1 : 1);
    float bStep = static_cast<float>(b2 - b1) / (length > 1 ? length - 1 : 1);
    
    for (int i = 0; i < length; ++i) {
        int r = r1 + static_cast<int>(rStep * i);
        int g = g1 + static_cast<int>(gStep * i);
        int b = b1 + static_cast<int>(bStep * i);
        cout << "\033[38;2;" << r << ";" << g << ";" << b << "m" << text[i] << flush;
        
        if (text[i] != '\n' && text[i] != ' ') {
            this_thread::sleep_for(chrono::milliseconds(delay_ms));
        }
    }
    cout << RESET;
}
string getHiddenInput() {
    string password;
    struct termios t_old, t_new;

    tcgetattr(STDIN_FILENO, &t_old);
    t_new = t_old;
    t_new.c_lflag &= ~ECHO;

    tcsetattr(STDIN_FILENO, TCSANOW, &t_new);
    cin >> password;
    tcsetattr(STDIN_FILENO, TCSANOW, &t_old);

    cout << endl; 
    return password;
}
bool isValidPassword(const string& pw) {
    if (pw.length() < 6) {
        printTypewriter(BOLD + RED + "Error: Password must be at least 6 characters long." + RESET + "\n");
        return false;
    }
    for (char c : pw) {
        if (c == ' ') {
            printTypewriter(BOLD + RED + "Error: Password cannot contain spaces." + RESET + "\n");
            return false;
        }
    }

    return true;
}
