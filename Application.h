#pragma once

#include <string>

#include "PasswordGenerator.h"
#include "PasswordEvaluator.h"
#include "RecommendationGenerator.h"

class Application{
private:
    PasswordGenerator generator;
    PasswordEvaluator evaluator;
    RecommendationGenerator recommendationGenerator;

    void showMenu() const;
    int readNumber(const std::string& message, int min, int max) const;
    bool readBool(const std::string& message) const;

    void generatePassword();
    void checkPassword() const;
    void printEvaluation(const std::string& password) const;

    std::string getLevelName(StrengthLevel level) const;
    std::string getLevelColor(StrengthLevel level) const;

public:
    explicit Application(const std::string& dictionaryFilename);
    void run();
};