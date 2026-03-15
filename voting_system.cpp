#include "voting_system.h"
#include "utils.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <limits>
#include <sstream>

using namespace std;

VotingSystem::VotingSystem(const string& pin) : adminPIN(pin) {
    try {
        fileHandler.loadCandidates(candidates);
        fileHandler.loadVoters(voters);
    } catch (const exception& e) {
        cerr << "Error during initialization: " << e.what() << "\n";
    }
}

void VotingSystem::displayCandidates() const {
    printTypewriter(BOLD + BLUE + "\n--- Candidates List ---" + RESET + "\n");
    if (candidates.empty()) {
        printTypewriter(YELLOW + "No candidates available." + RESET + "\n");
        return;
    }
    
    stringstream ss;
    ss << CYAN << left << setw(5) << "ID" << "Name" << RESET << "\n";
    ss << "-----------------------\n";
    for (const auto& candidate : candidates) {
        ss << left << setw(5) << candidate.getId() << candidate.getName() << "\n";
    }
    printTypewriter(ss.str(), 5);
}

void VotingSystem::displayVoters() const {
    printTypewriter(BOLD + BLUE + "\n--- Registered Voters List ---" + RESET + "\n");
    if (voters.empty()) {
        printTypewriter(YELLOW + "No voters registered." + RESET + "\n");
        return;
    }

    stringstream ss;
    ss << CYAN << left << setw(15) << "Voter ID" << setw(30) << "Name" << "Has Voted" << RESET << "\n";
    ss << "------------------------------------------------------------\n";
    for (const auto& voter : voters) {
        ss << left << setw(15) << voter.getId() 
           << setw(30) << voter.getName() 
           << (voter.getHasVoted() ? (GREEN + "Yes" + RESET) : (RED + "No" + RESET)) << "\n";
    }
    printTypewriter(ss.str(), 5);
}

void VotingSystem::displayResults() const {
    printTypewriter(BOLD + MAGENTA + "\n--- Voting Results ---" + RESET + "\n");
    if (candidates.empty()) {
        printTypewriter(YELLOW + "No candidates available." + RESET + "\n");
        return;
    }

    stringstream ss;
    ss << CYAN << left << setw(5) << "ID" << setw(20) << "Name" << setw(10) << "Votes" << "Percentage" << RESET << "\n";
    ss << "---------------------------------------------------\n";
    
    int totalVotes = 0;
    const Candidate* winner = nullptr;

    for (const auto& candidate : candidates) {
        totalVotes += candidate.getVoteCount();
        if (winner == nullptr || candidate.getVoteCount() > winner->getVoteCount()) {
            winner = &candidate;
        }
    }

    for (const auto& candidate : candidates) {
        double percentage = 0.0;
        if (totalVotes > 0) {
            percentage = (static_cast<double>(candidate.getVoteCount()) / totalVotes) * 100.0;
        }

        ss << left << setw(5) << candidate.getId() 
             << setw(20) << candidate.getName() 
             << setw(10) << candidate.getVoteCount() 
             << fixed << setprecision(2) << percentage << "%\n";
    }

    ss << "---------------------------------------------------\n";
    ss << BOLD << "Total Votes Cast: " << totalVotes << RESET << "\n";
    printTypewriter(ss.str(), 5);

    if (totalVotes > 0 && winner != nullptr) {
        bool isTie = false;
        for (const auto& candidate : candidates) {
            if (candidate.getId() != winner->getId() && candidate.getVoteCount() == winner->getVoteCount()) {
                isTie = true;
                break;
            }
        }

        printTypewriter(BOLD + CYAN + "\nResult: " + RESET);
        if (isTie) {
            printTypewriter(BOLD + YELLOW + "It's a tie!" + RESET + "\n");
        } else {
            printTypewriter(BOLD + GREEN + winner->getName() + " is leading/winning with " + to_string(winner->getVoteCount()) + " votes!" + RESET + "\n");
        }
    } else {
        printTypewriter(BOLD + YELLOW + "\nResult: No votes cast yet." + RESET + "\n");
    }
}

void VotingSystem::addCandidateInteractive() {
    int id;
    string name;

    printTypewriter(YELLOW + "\nEnter new Candidate ID: " + RESET);
    cin >> id;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        printTypewriter(BOLD + RED + "Invalid input for ID." + RESET + "\n");
        return;
    }

    for (const auto& candidate : candidates) {
        if (candidate.getId() == id) {
            throw invalid_argument(string(BOLD) + RED + "Candidate ID already exists!" + string(RESET));
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    printTypewriter(YELLOW + "Enter new Candidate Name: " + RESET);
    getline(cin, name);

    candidates.push_back(Candidate(id, name));
    printTypewriter(BOLD + GREEN + "Candidate '" + name + "' added successfully!" + RESET + "\n");
    
    try {
        fileHandler.saveCandidates(candidates);
    } catch (const exception& e) {
        cerr << BOLD << RED << e.what() << RESET << "\n";
    }
}

void VotingSystem::updateCandidateInteractive() {
    int id;
    printTypewriter(YELLOW + "\nEnter Candidate ID to Update: " + RESET);
    cin >> id;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        printTypewriter(BOLD + RED + "Invalid input for ID." + RESET + "\n");
        return;
    }

    bool found = false;
    for (auto& candidate : candidates) {
        if (candidate.getId() == id) {
            found = true;
            string newName;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            printTypewriter(YELLOW + "Enter new Name for Candidate '" + candidate.getName() + "': " + RESET);
            getline(cin, newName);
            
            candidate.setName(newName);
            
            try {
                fileHandler.saveCandidates(candidates);
                printTypewriter(BOLD + GREEN + "Candidate completely updated!" + RESET + "\n");
            } catch (const exception& e) {
                cerr << BOLD << RED << e.what() << RESET << "\n";
            }
            break;
        }
    }

    if (!found) {
        printTypewriter(BOLD + RED + "Error: Candidate ID " + to_string(id) + " not found!" + RESET + "\n");
    }
}

void VotingSystem::deleteCandidateInteractive() {
    int id;
    printTypewriter(YELLOW + "\nEnter Candidate ID to Delete: " + RESET);
    cin >> id;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        printTypewriter(BOLD + RED + "Invalid input for ID." + RESET + "\n");
        return;
    }

    bool found = false;
    for (auto it = candidates.begin(); it != candidates.end(); ++it) {
        if (it->getId() == id) {
            found = true;
            printTypewriter(BOLD + RED + "Are you sure you want to permanently delete Candidate '" + it->getName() + "'? (y/n): " + RESET);
            char confirm;
            cin >> confirm;

            if (confirm == 'y' || confirm == 'Y') {
                candidates.erase(it);
                
                try {
                    fileHandler.saveCandidates(candidates);
                    printTypewriter(BOLD + GREEN + "Candidate successfully deleted." + RESET + "\n");
                } catch (const exception& e) {
                    cerr << BOLD << RED << e.what() << RESET << "\n";
                }
            } else {
                printTypewriter(YELLOW + "Deletion cancelled." + RESET + "\n");
            }
            break; 
        }
    }

    if (!found) {
        printTypewriter(BOLD + RED + "Error: Candidate ID " + to_string(id) + " not found!" + RESET + "\n");
    }
}

bool VotingSystem::verifyAdminPIN() const {
    printTypewriter(YELLOW + "\nEnter Admin PIN to confirm: " + RESET);
    string pin = getHiddenInput();
    if (pin != adminPIN) {
        printTypewriter(BOLD + RED + "Incorrect PIN. Action aborted." + RESET + "\n");
        return false;
    }
    return true;
}

void VotingSystem::addVoterInteractive() {
    if (!verifyAdminPIN()) return;

    string id, pw, name;
    printTypewriter(YELLOW + "\nEnter new Voter ID: " + RESET);
    cin >> id;

    for (const auto& v : voters) {
        if (v.getId() == id) {
            printTypewriter(BOLD + RED + "Voter ID already exists!" + RESET + "\n");
            return;
        }
    }

    do {
        printTypewriter(YELLOW + "Enter Password (Min 6 chars, no spaces): " + RESET);
        pw = getHiddenInput();
    } while (!isValidPassword(pw));

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    printTypewriter(YELLOW + "Enter Full Name: " + RESET);
    getline(cin, name);

    voters.push_back(Voter(id, pw, name, false));
    printTypewriter(BOLD + GREEN + "Voter '" + name + "' added successfully!" + RESET + "\n");
    
    try {
        fileHandler.saveVoters(voters);
    } catch (const exception& e) {
        cerr << BOLD << RED << e.what() << RESET << "\n";
    }
}

void VotingSystem::updateVoterInteractive() {
    if (!verifyAdminPIN()) return;

    string id;
    printTypewriter(YELLOW + "\nEnter Voter ID to Update: " + RESET);
    cin >> id;

    bool found = false;
    for (auto& v : voters) {
        if (v.getId() == id) {
            found = true;
            printTypewriter(CYAN + "1. Update Name\n" + RESET);
            printTypewriter(CYAN + "2. Reset Password\n" + RESET);
            printTypewriter(CYAN + "3. Both\n" + RESET);
            printTypewriter(YELLOW + "Choose option: " + RESET);
            
            int choice;
            cin >> choice;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                printTypewriter(BOLD + RED + "Invalid input." + RESET + "\n");
                return;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            if (choice == 1 || choice == 3) {
                string newName;
                printTypewriter(YELLOW + "Enter new Name: " + RESET);
                getline(cin, newName);
                v.setName(newName);
            }
            if (choice == 2 || choice == 3) {
                string newPw;
                do {
                    printTypewriter(YELLOW + "Enter new Password: " + RESET);
                    newPw = getHiddenInput();
                } while (!isValidPassword(newPw));
                v.setPassword(newPw);
            }
            
            try {
                fileHandler.saveVoters(voters);
                printTypewriter(BOLD + GREEN + "Voter successfully updated!" + RESET + "\n");
            } catch (const exception& e) {
                cerr << BOLD << RED << e.what() << RESET << "\n";
            }
            break;
        }
    }

    if (!found) {
        printTypewriter(BOLD + RED + "Error: Voter ID not found!" + RESET + "\n");
    }
}

void VotingSystem::deleteVoterInteractive() {
    if (!verifyAdminPIN()) return;

    string id;
    printTypewriter(YELLOW + "\nEnter Voter ID to Delete: " + RESET);
    cin >> id;

    bool found = false;
    for (auto it = voters.begin(); it != voters.end(); ++it) {
        if (it->getId() == id) {
            found = true;
            printTypewriter(BOLD + RED + "Permanently delete Voter '" + it->getName() + "'? (y/n): " + RESET);
            char confirm;
            cin >> confirm;

            if (confirm == 'y' || confirm == 'Y') {
                voters.erase(it);
                try {
                    fileHandler.saveVoters(voters);
                    printTypewriter(BOLD + GREEN + "Voter deleted." + RESET + "\n");
                } catch (const exception& e) {
                    cerr << BOLD << RED << e.what() << RESET << "\n";
                }
            } else {
                printTypewriter(YELLOW + "Cancelled." + RESET + "\n");
            }
            break;
        }
    }

    if (!found) {
        printTypewriter(BOLD + RED + "Error: Voter ID not found!" + RESET + "\n");
    }
}

void VotingSystem::resetElection() {
    if (!verifyAdminPIN()) return;

    printTypewriter(BOLD + RED + "\nAre you sure you want to reset the election? This will clear all votes! (y/n): " + RESET);
    char confirm;
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        for (auto& candidate : candidates) {
            candidate.setVoteCount(0);
        }
        for (auto& voter : voters) {
            voter.setHasVoted(false);
        }
        
        try {
            fileHandler.saveCandidates(candidates);
            fileHandler.saveVoters(voters);
            printTypewriter(BOLD + GREEN + "Election has been successfully reset. All votes cleared." + RESET + "\n");
        } catch (const exception& e) {
            cerr << BOLD << RED << e.what() << RESET << "\n";
        }
    } else {
        printTypewriter(YELLOW + "Reset cancelled." + RESET + "\n");
    }
}

void VotingSystem::adminLogin() {
    string pin;
    printTypewriter(BOLD + BLUE + "\n--- Admin Login ---" + RESET + "\n");
    printTypewriter(YELLOW + "Enter Admin PIN: " + RESET);
    pin = getHiddenInput();

    if (pin != adminPIN) {
        printTypewriter(BOLD + RED + "Incorrect PIN. Access Denied." + RESET + "\n");
        return;
    }

    int choice;
    do {
        printGradientTypewriter("\n=== Admin Panel ===\n", 0, 255, 255, 255, 0, 255, 15);
        printTypewriter(CYAN + "1. Add Candidate\n" + RESET);
        printTypewriter(CYAN + "2. Update Candidate\n" + RESET);
        printTypewriter(RED + "3. Delete Candidate\n" + RESET);
        printTypewriter(CYAN + "4. View All Candidates\n" + RESET);
        printTypewriter(CYAN + "5. Add Voter\n" + RESET);
        printTypewriter(CYAN + "6. Update Voter\n" + RESET);
        printTypewriter(RED + "7. Delete Voter\n" + RESET);
        printTypewriter(CYAN + "8. View All Registered Voters\n" + RESET);
        printTypewriter(CYAN + "9. View Results\n" + RESET);
        printTypewriter(RED + "10. Reset Election\n" + RESET);
        printTypewriter(CYAN + "11. Logout" + RESET + "\n");
        printTypewriter(YELLOW + "Enter your choice: " + RESET);
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            printTypewriter(BOLD + RED + "Invalid input. Please enter a number." + RESET + "\n");
            continue;
        }

        try {
            switch (choice) {
                case 1:
                    addCandidateInteractive();
                    break;
                case 2:
                    updateCandidateInteractive();
                    break;
                case 3:
                    deleteCandidateInteractive();
                    break;
                case 4:
                    displayCandidates();
                    break;
                case 5:
                    addVoterInteractive();
                    break;
                case 6:
                    updateVoterInteractive();
                    break;
                case 7:
                    deleteVoterInteractive();
                    break;
                case 8:
                    displayVoters();
                    break;
                case 9:
                    displayResults();
                    break;
                case 10:
                    resetElection();
                    break;
                case 11:
                    printTypewriter(GREEN + "Logging out of Admin Panel..." + RESET + "\n");
                    break;
                default:
                    printTypewriter(BOLD + RED + "Invalid choice. Please try again." + RESET + "\n");
            }
        } catch (const invalid_argument& e) {
            printTypewriter(string(e.what()) + "\n");
        }
    } while (choice != 11);
}

void VotingSystem::registerVoter() {
    string id, pw, name;
    printTypewriter(BOLD + BLUE + "\n--- Voter Registration ---" + RESET + "\n");
    printTypewriter(YELLOW + "Enter new Voter ID: " + RESET);
    cin >> id;

    for (const auto& v : voters) {
        if (v.getId() == id) {
            throw invalid_argument(string(BOLD) + RED + "Voter ID already exists!" + string(RESET));
        }
    }

    do {
        printTypewriter(YELLOW + "Enter Password (Min 6 chars, no spaces): " + RESET);
        pw = getHiddenInput();
    } while (!isValidPassword(pw));

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    printTypewriter(YELLOW + "Enter Full Name: " + RESET);
    getline(cin, name);

    voters.push_back(Voter(id, pw, name, false));
    printTypewriter(BOLD + GREEN + "Registration successful for " + name + "!" + RESET + "\n");
    
    try {
        fileHandler.saveVoters(voters);
    } catch (const exception& e) {
        cerr << BOLD << RED << e.what() << RESET << "\n";
    }
}

void VotingSystem::voterPanel(Voter* currentVoter) {
    int choice;
    do {
        printTypewriter(BOLD + MAGENTA + "\n=== Voter Panel (" + currentVoter->getName() + ") ===" + RESET + "\n");
        printTypewriter(CYAN + "1. Vote\n" + RESET);
        printTypewriter(CYAN + "2. Logout" + RESET + "\n");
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
                if (currentVoter->getHasVoted()) {
                    printTypewriter(BOLD + RED + "Error: You have already cast your vote." + RESET + "\n");
                } else if (candidates.empty()) {
                    printTypewriter(YELLOW + "No candidates available to vote for." + RESET + "\n");
                } else {
                    displayCandidates();
                    printTypewriter(YELLOW + "\nEnter Candidate ID to vote: " + RESET);

                    int candidateId;
                    cin >> candidateId;

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        printTypewriter(BOLD + RED + "Invalid input. Vote cancelled." + RESET + "\n");
                        continue;
                    }

                    bool found = false;
                    for (auto& candidate : candidates) {
                        if (candidate.getId() == candidateId) {
                            candidate.addVote();
                            currentVoter->setHasVoted(true);
                            
                            printTypewriter(BOLD + GREEN + "Vote successfully cast for " + candidate.getName() + "!" + RESET + "\n");
                            
                            try {
                                fileHandler.saveCandidates(candidates);
                                fileHandler.saveVoters(voters);
                            } catch (const exception& e) {
                                cerr << BOLD << RED << e.what() << RESET << "\n";
                            }
                            
                            found = true;
                            break;
                        }
                    }
                    if (!found) printTypewriter(BOLD + RED + "Error: Candidate ID " + to_string(candidateId) + " not found. Vote cancelled." + RESET + "\n");
                }
                break;
            case 2:
                printTypewriter(GREEN + "Logging out..." + RESET + "\n");
                break;
            default:
                printTypewriter(BOLD + RED + "Invalid choice. Please try again." + RESET + "\n");
        }
    } while (choice != 2);
}

void VotingSystem::voterGateway() {
    int choice;
    printTypewriter(BOLD + BLUE + "\n--- Voter Gateway ---" + RESET + "\n");
    printTypewriter(CYAN + "1. Login\n" + RESET);
    printTypewriter(CYAN + "2. Register New Voter\n" + RESET);
    printTypewriter(CYAN + "3. Back" + RESET + "\n");
    printTypewriter(YELLOW + "Enter choice: " + RESET);
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        printTypewriter(BOLD + RED + "Invalid input." + RESET + "\n");
        return;
    }

    try {
        if (choice == 2) {
            registerVoter();
            return;
        } else if (choice == 3) {
            return;
        } else if (choice != 1) {
            printTypewriter(BOLD + RED + "Invalid choice." + RESET + "\n");
            return;
        }
    } catch (const invalid_argument& e) {
        printTypewriter(string(e.what()) + "\n");
        return; 
    }

    string id, pw;
    printTypewriter(BOLD + BLUE + "\n--- Voter Login ---" + RESET + "\n");
    printTypewriter(YELLOW + "Enter Voter ID: " + RESET);
    cin >> id;
    printTypewriter(YELLOW + "Enter Password: " + RESET);
    pw = getHiddenInput();

    Voter* currentVoter = nullptr;
    for (auto& v : voters) {
        if (v.getId() == id && v.getPassword() == pw) {
            currentVoter = &v;
            break;
        }
    }

    if (currentVoter == nullptr) {
        printTypewriter(BOLD + RED + "Invalid Voter ID or Password." + RESET + "\n");
        return;
    }

    voterPanel(currentVoter);
}
