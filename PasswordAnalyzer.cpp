#include "PasswordAnalyzer.h"
#include "CharacterSets.h"

#include <set>
#include <cmath>
#include <stdexcept>

void PasswordAnalyzer::countCharacters(const std::string& password, PasswordAnalysis& result) const{
    std::set<char> uniqueCharacters;

    for (char symbol : password){
        uniqueCharacters.insert(symbol);

        if (CharacterSets::LOWERCASE.find(symbol)!= std::string::npos){
            ++result.lowercaseCount;
        }else if (CharacterSets::UPPERCASE.find(symbol) != std::string::npos){
            ++result.uppercaseCount;
        }else if (CharacterSets::DIGITS.find(symbol) != std::string::npos){
            ++result.digitsCount;
        }else if (CharacterSets::SPECIAL.find(symbol) != std::string::npos){
            ++result.specialCount;
        }else{
            throw std::invalid_argument("Unsupported password character");
        }
    }

    result.uniqueCount = uniqueCharacters.size();
}

std::size_t PasswordAnalyzer::calculateAlphabetSize(const PasswordAnalysis& result) const{
    std::size_t alphabetSize = 0;
    if (result.lowercaseCount > 0)  alphabetSize += CharacterSets::LOWERCASE.size();
    if (result.uppercaseCount > 0)  alphabetSize += CharacterSets::UPPERCASE.size();
    if (result.digitsCount > 0)     alphabetSize += CharacterSets::DIGITS.size();
    if (result.specialCount > 0)    alphabetSize += CharacterSets::SPECIAL.size();

    return alphabetSize;
}

double PasswordAnalyzer::calculateEntropy(const PasswordAnalysis& result) const{
    if (result.alphabetSize == 0)   return 0.0;

    return result.length * std::log2(result.alphabetSize);
}

double PasswordAnalyzer::calculateDiversity(const PasswordAnalysis& result) const{
    if (result.length == 0) return 0.0;

    return static_cast<double>(result.uniqueCount) / result.length;
}

PasswordAnalysis PasswordAnalyzer::analyze(const std::string& password) const{
    PasswordAnalysis result;
    result.length = password.size();
    countCharacters(password, result);
    result.alphabetSize = calculateAlphabetSize(result);
    result.entropy = calculateEntropy(result);
    result.diversity = calculateDiversity(result);
    return result;
}