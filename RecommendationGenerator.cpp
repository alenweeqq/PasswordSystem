#include "RecommendationGenerator.h"
#include "CharacterSets.h"

#include <regex>
#include <cctype>

bool RecommendationGenerator::hasSequence(const std::string& password) const{
    std::string normalized = password;

    for (char& symbol : normalized){
        symbol = static_cast<char>(std::tolower(static_cast<unsigned char>(symbol)));
    }

    const std::string& letters = CharacterSets::LOWERCASE;
    const std::string& digits = CharacterSets::DIGITS;

    const std::string reverseLetters(letters.rbegin(), letters.rend());
    const std::string reverseDigits(digits.rbegin(), digits.rend());

    for (std::size_t i = 0; i + 4 <= normalized.size(); ++i){
        std::string part = normalized.substr(i, 4);

        if (letters.find(part) != std::string::npos ||digits.find(part) != std::string::npos ||
            reverseLetters.find(part) != std::string::npos || reverseDigits.find(part) != std::string::npos) return true;
    }

    return false;
}

bool RecommendationGenerator::hasDate(const std::string& password) const{
    static const std::regex datePattern(
        R"((0[1-9]|[12][0-9]|3[01])([./-]?)(0[1-9]|1[0-2])\2(19|20)[0-9]{2})"
    );

    return std::regex_search(password, datePattern);
}

bool RecommendationGenerator::hasRepeatedCharacters(const std::string& password) const{
    for (std::size_t i = 3; i < password.size(); ++i){
        if (password[i] == password[i - 1] &&
            password[i] == password[i - 2] &&
            password[i] == password[i - 3]) return true;
    }

    return false;
}

std::vector<std::string> RecommendationGenerator::generate(const std::string& password, const PasswordEvaluation& evaluation) const{
    std::vector<std::string> recommendations;
    const PasswordAnalysis& analysis = evaluation.analysis;

    if (analysis.length == 0){
        recommendations.push_back("Enter a non-empty password");
        return recommendations;
    }

    if (evaluation.foundInDictionary) recommendations.push_back("Replace the password with a new random password");

    if (analysis.entropy < 80.0){
        recommendations.push_back("Increase the password length");

        if (analysis.lowercaseCount == 0) recommendations.push_back("Consider adding lowercase letters");
        if (analysis.uppercaseCount == 0) recommendations.push_back("Consider adding uppercase letters");
        if (analysis.digitsCount == 0)    recommendations.push_back("Consider adding digits");
        if (analysis.specialCount == 0)   recommendations.push_back("Consider adding special characters");
    }

    if (analysis.diversity < 0.5) recommendations.push_back("Avoid excessive character repetition");
    if (hasSequence(password)) recommendations.push_back("Avoid consecutive letters and digits");
    if (hasDate(password)) recommendations.push_back("Avoid dates and personal information");
    if (hasRepeatedCharacters(password)) recommendations.push_back("Avoid identical characters in a row");

    if (recommendations.empty()) recommendations.push_back("No weaknesses detected by the current criteria");

    return recommendations;
}