#pragma once

#include <string>
#include <vector>
#include <memory>
#include "PasswordAnalyzer.h"
#include "StrengthCriterion.h"

enum class StrengthLevel{
    ExtremelyWeak,
    VeryWeak,
    Weak,
    BelowAverage,
    Average,
    AboveAverage,
    Strong,
    VeryStrong,
    ExtremelyStrong
};

struct PasswordEvaluation{
    PasswordAnalysis analysis;
    double score = 0.0;
    StrengthLevel level = StrengthLevel::ExtremelyWeak;
    bool foundInDictionary = false;
};

class PasswordEvaluator{
private:
    PasswordAnalyzer analyzer;
    std::shared_ptr<DictionaryCriterion> dictionary;
    std::vector<std::shared_ptr<StrengthCriterion>> criteria;
    StrengthLevel determineLevel(double score) const;

public:
    explicit PasswordEvaluator(const std::string& dictionaryFilename);
    PasswordEvaluation evaluate( const std::string& password ) const;
};