#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <vector>
#include "models.h"

class FileHandler {
private:
    const std::string CANDIDATES_FILE = "candidates.bin";
    const std::string VOTERS_FILE = "voters.bin";

public:
    void loadCandidates(std::vector<Candidate>& candidates);
    void saveCandidates(const std::vector<Candidate>& candidates) const;
    void loadVoters(std::vector<Voter>& voters);
    void saveVoters(const std::vector<Voter>& voters) const;
};

#endif
