#include <iostream>
#include <limits>
#include <thread>
#include <chrono>
#include "voting_system.h"
#include "utils.h"

using namespace std;

int main() {
    printTypewriter(BOLD + CYAN + "\nYour Voting System Initializing..." + RESET + "\n", 40);
    std::this_thread::sleep_for(std::chrono::seconds(1));

    VotingSystem sys("1234");
    printTypewriter(GREEN + "Initialization Complete." + RESET + "\n", 30);

    int choice;
    do {
        printGradientTypewriter("\n=== Vansh & Arnab's Voting System ===\n", 0, 255, 255, 255, 0, 255, 20);
        printTypewriter(CYAN + "1. Admin Login\n" + RESET);
        printTypewriter(CYAN + "2. Voter Login\n" + RESET);
        printTypewriter(CYAN + "3. Exit" + RESET + "\n");
        printTypewriter(YELLOW + "Enter your choice: " + RESET);
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            printTypewriter(BOLD + RED + "Invalid input. Please enter a number." + RESET + "\n");
            continue;
        }

        switch (choice) {
            case 1:
                sys.adminLogin();
                break;
            case 2:
                sys.voterGateway();
                break;
            case 3:
                printTypewriter(BOLD + GREEN + "Exiting system. Goodbye!" + RESET + "\n");
                break;
            default:
                printTypewriter(BOLD + RED + "Invalid choice. Please try again." + RESET + "\n");
        }
    } while (choice != 3);

    return 0;
}
