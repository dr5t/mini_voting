#ifndef VOTING_SYSTEM_H
#define VOTING_SYSTEM_H

#include <vector>
#include <string>
#include "models.h"
#include "file_handler.h"

class VotingSystem {
private:
    std::vector<Candidate> candidates;
    std::vector<Voter> voters;
    std::string adminPIN;
    FileHandler fileHandler;

    bool verifyAdminPIN() const;
    void displayCandidates() const;
    void displayVoters() const;
    void displayResults() const;
    void addCandidateInteractive();
    void updateCandidateInteractive();
    void deleteCandidateInteractive();
    void addVoterInteractive();
    void updateVoterInteractive();
    void deleteVoterInteractive();
    void resetElection();
    
    void registerVoter();
    void voterPanel(Voter* currentVoter);

public:
    VotingSystem(const std::string& pin);
    void adminLogin();
    void voterGateway();
};

#endif
