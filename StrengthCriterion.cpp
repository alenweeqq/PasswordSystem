#include "StrengthCriterion.h"
#include <algorithm>
#include <fstream>
#include <stdexcept>

double EntropyCriterion::evaluate(const std::string& password,const PasswordAnalysis& analysis, double score) const{
    const double targetEntropy = 80.0;
    return std::min(100.0,analysis.entropy / targetEntropy * 100.0);
}

double DiversityCriterion::evaluate(const std::string& password,const PasswordAnalysis& analysis,double score) const{
    return score * analysis.diversity;
}

DictionaryCriterion::DictionaryCriterion(const std::string& filename){
    std::ifstream file(filename);
    if (!file.is_open()) throw std::runtime_error("Cannot open password dictionary");
    std::string line;

    while (std::getline(file, line)){
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) weakPasswords.insert(line);
    }

    if (file.bad()) throw std::runtime_error("Cannot read password dictionary");
}

bool DictionaryCriterion::contains( const std::string& password) const{
    return weakPasswords.contains(password);
}

double DictionaryCriterion::evaluate(const std::string& password,const PasswordAnalysis& analysis,double score) const{
    if (contains(password)) return score / 3.0;

    return score;
}