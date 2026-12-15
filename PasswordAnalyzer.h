#pragma once

#include <string>
#include <cstddef>

struct PasswordAnalysis{
    std::size_t length = 0;
    std::size_t lowercaseCount = 0;
    std::size_t uppercaseCount = 0;
    std::size_t digitsCount = 0;
    std::size_t specialCount = 0;
    std::size_t uniqueCount = 0;
    std::size_t alphabetSize = 0;
    double entropy = 0.0;
    double diversity = 0.0;
};

class PasswordAnalyzer{
private:
    void countCharacters(const std::string& password, PasswordAnalysis& result) const;
    std::size_t calculateAlphabetSize(const PasswordAnalysis& result) const;
    double calculateEntropy(const PasswordAnalysis& result) const;
    double calculateDiversity(const PasswordAnalysis& result) const;

public:
    PasswordAnalysis analyze(const std::string& password) const;
};