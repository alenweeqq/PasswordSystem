#pragma once

#include <string>
#include <unordered_set>
#include "PasswordAnalyzer.h"

class StrengthCriterion{
public:
    virtual double evaluate(const std::string& password,const PasswordAnalysis& analysis, double score) const = 0;
    virtual ~StrengthCriterion() = default;
};

class EntropyCriterion : public StrengthCriterion{
public:
    double evaluate(const std::string& password, const PasswordAnalysis& analysis, double score) const override;
};

class DiversityCriterion : public StrengthCriterion{
public:
    double evaluate(const std::string& password,const PasswordAnalysis& analysis, double score) const override;
};

class DictionaryCriterion : public StrengthCriterion{
private:
    std::unordered_set<std::string> weakPasswords;

public:
    explicit DictionaryCriterion(const std::string& filename);
    bool contains(const std::string& password) const;
    double evaluate(const std::string& password, const PasswordAnalysis& analysis, double score ) const override;
};