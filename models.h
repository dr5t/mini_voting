#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <cstring>

class Candidate {
private:
    int id;
    char name[50];
    int voteCount;

public:
    Candidate() : id(0), voteCount(0) {
        std::memset(name, 0, sizeof(name));
    }

    Candidate(int id, const std::string& candidateName, int votes = 0) 
        : id(id), voteCount(votes) {
        std::memset(name, 0, sizeof(name));
        std::strncpy(name, candidateName.c_str(), sizeof(name) - 1);
    }

    int getId() const { return id; }
    std::string getName() const { return std::string(name); }
    int getVoteCount() const { return voteCount; }

    void addVote() { voteCount++; }
    void setVoteCount(int count) { voteCount = count; }
    
    void setName(const std::string& newName) {
        std::memset(name, 0, sizeof(name));
        std::strncpy(name, newName.c_str(), sizeof(name) - 1);
    }
};

class Voter {
private:
    char id[20];
    char password[20];
    char name[50];
    bool hasVoted;

public:
    Voter() : hasVoted(false) {
        std::memset(id, 0, sizeof(id));
        std::memset(password, 0, sizeof(password));
        std::memset(name, 0, sizeof(name));
    }

    Voter(const std::string& idStr, const std::string& pw, const std::string& nameStr, bool voted = false) 
        : hasVoted(voted) {
        std::memset(id, 0, sizeof(id));
        std::memset(password, 0, sizeof(password));
        std::memset(name, 0, sizeof(name));

        std::strncpy(id, idStr.c_str(), sizeof(id) - 1);
        std::strncpy(password, pw.c_str(), sizeof(password) - 1);
        std::strncpy(name, nameStr.c_str(), sizeof(name) - 1);
    }

    std::string getId() const { return std::string(id); }
    std::string getPassword() const { return std::string(password); }
    std::string getName() const { return std::string(name); }
    bool getHasVoted() const { return hasVoted; }

    void setHasVoted(bool voted) { hasVoted = voted; }
    
    void setName(const std::string& newName) {
        std::memset(name, 0, sizeof(name));
        std::strncpy(name, newName.c_str(), sizeof(name) - 1);
    }
    
    void setPassword(const std::string& newPw) {
        std::memset(password, 0, sizeof(password));
        std::strncpy(password, newPw.c_str(), sizeof(password) - 1);
    }
};

#endif
