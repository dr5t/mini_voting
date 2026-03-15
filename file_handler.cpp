#include "file_handler.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace std;

void FileHandler::loadCandidates(vector<Candidate>& candidates) {
    ifstream inFile(CANDIDATES_FILE, ios::binary);
    if (!inFile) return;

    Candidate temp;
    while (inFile.read(reinterpret_cast<char*>(&temp), sizeof(Candidate))) {
        candidates.push_back(temp);
    }
    
    if (inFile.bad()) {
        throw runtime_error("Critical failure during binary Candidate file load.");
    }
}

void FileHandler::saveCandidates(const vector<Candidate>& candidates) const {
    ofstream outFile(CANDIDATES_FILE, ios::binary | ios::trunc);
    if (!outFile) {
        throw runtime_error("Error opening binary Candidates file for writing.");
    }

    for (const auto& candidate : candidates) {
        outFile.write(reinterpret_cast<const char*>(&candidate), sizeof(Candidate));
    }
}

void FileHandler::loadVoters(vector<Voter>& voters) {
    ifstream inFile(VOTERS_FILE, ios::binary);
    if (!inFile) return;

    Voter temp;
    while (inFile.read(reinterpret_cast<char*>(&temp), sizeof(Voter))) {
        voters.push_back(temp);
    }

    if (inFile.bad()) {
        throw runtime_error("Critical failure during binary Voter file load.");
    }
}

void FileHandler::saveVoters(const vector<Voter>& voters) const {
    ofstream outFile(VOTERS_FILE, ios::binary | ios::trunc);
    if (!outFile) {
        throw runtime_error("Error opening binary Voters file for writing.");
    }

    for (const auto& voter : voters) {
        outFile.write(reinterpret_cast<const char*>(&voter), sizeof(Voter));
    }
}
