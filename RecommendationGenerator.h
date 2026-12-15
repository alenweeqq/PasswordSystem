#pragma once

#include <string>
#include <vector>

#include "PasswordEvaluator.h"

class RecommendationGenerator{
private:
    bool hasSequence(const std::string& password) const;
    bool hasDate(const std::string& password) const;
    bool hasRepeatedCharacters(const std::string& password) const;

public:
    std::vector<std::string> generate(const std::string& password, const PasswordEvaluation& evaluation) const;
};