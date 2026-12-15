#include "Application.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

Application::Application(const std::string& dictionaryFilename)
 : evaluator(dictionaryFilename){
}

void Application::showMenu() const{
    std::cout << "\n===== PASSWORD SYSTEM =====\n";
    std::cout << "1. Generate password\n";
    std::cout << "2. Check password\n";
    std::cout << "0. Exit\n";
}

int Application::readNumber(const std::string& message, int min, int max) const{
    std::string line;
    int number;
    char extra;

    while (true){
        std::cout << message;
        if (!std::getline(std::cin, line)) throw std::runtime_error("Input closed");
        std::istringstream stream(line);
        if (stream >> number && !(stream >> extra) && number >= min && number <= max) return number;

        std::cout << "Invalid input. Enter a number from "<< min << " to " << max << '\n';
    }
}

bool Application::readBool(const std::string& message) const{
    return readNumber(message, 0, 1) == 1;
}

void Application::generatePassword(){
    int length = readNumber("Password length: ", 1, 128);

    bool lowercase = readBool("Use lowercase letters (1/0): ");
    bool uppercase = readBool("Use uppercase letters (1/0): ");
    bool digits = readBool("Use digits (1/0): ");
    bool special = readBool("Use special characters (1/0): ");

    PasswordSettings settings(length, lowercase, uppercase, digits, special);
    std::string password = generator.generate(settings);
    std::cout << "\nGenerated password: " << password << '\n';
    printEvaluation(password);
}

void Application::checkPassword() const{
    std::string password;
    std::cout << "Enter password: ";
    if (!std::getline(std::cin, password)) throw std::runtime_error("Input closed");
    printEvaluation(password);
}

std::string Application::getLevelName(StrengthLevel level) const{
    switch (level){
        case StrengthLevel::ExtremelyWeak: return "Extremely weak";
        case StrengthLevel::VeryWeak:      return "Very weak";
        case StrengthLevel::Weak:          return "Weak";
        case StrengthLevel::BelowAverage:  return "Below average";
        case StrengthLevel::Average:       return "Average";
        case StrengthLevel::AboveAverage:  return "Above average";
        case StrengthLevel::Strong:        return "Strong";
        case StrengthLevel::VeryStrong:    return "Very strong";
        case StrengthLevel::ExtremelyStrong: return "Extremely strong";
    }

    return "Unknown";
}

std::string Application::getLevelColor(StrengthLevel level) const{
    switch (level){
        case StrengthLevel::ExtremelyWeak:
        case StrengthLevel::VeryWeak:
        case StrengthLevel::Weak:
            return "\033[31m";

        case StrengthLevel::BelowAverage:
        case StrengthLevel::Average:
        case StrengthLevel::AboveAverage:
            return "\033[33m";

        case StrengthLevel::Strong:
        case StrengthLevel::VeryStrong:
        case StrengthLevel::ExtremelyStrong:
            return "\033[32m";
    }

    return "\033[0m";
}

void Application::printEvaluation(const std::string& password) const{
    PasswordEvaluation result = evaluator.evaluate(password);
    const PasswordAnalysis& analysis = result.analysis;

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n===== PASSWORD ANALYSIS =====\n";
    std::cout << "Length: " << analysis.length << '\n';
    std::cout << "Lowercase letters: " << analysis.lowercaseCount << '\n';
    std::cout << "Uppercase letters: " << analysis.uppercaseCount << '\n';
    std::cout << "Digits: " << analysis.digitsCount << '\n';
    std::cout << "Special characters: " << analysis.specialCount << '\n';
    std::cout << "Unique characters: " << analysis.uniqueCount << '\n';
    std::cout << "Alphabet size: " << analysis.alphabetSize << '\n';
    std::cout << "Estimated entropy: " << analysis.entropy << " bits\n";
    std::cout << "Diversity: " << analysis.diversity * 100 << "%\n";

    std::cout << "Found in dictionary: "
              << (result.foundInDictionary ? "Yes" : "No") << '\n';

    std::cout << getLevelColor(result.level);
    std::cout << "\nScore: " << result.score << " / 100\n";

    int filled = static_cast<int>(result.score / 5);

    std::cout << "[" << std::string(filled, '#')
              << std::string(20 - filled, '-') << "]\n";

    std::cout << "Strength: " << getLevelName(result.level);
    std::cout << "\033[0m\n";

    std::vector<std::string> recommendations =
        recommendationGenerator.generate(password, result);

    std::cout << "\nRecommendations:\n";

    for (const std::string& recommendation : recommendations){
        std::cout << "- " << recommendation << '\n';
    }
}

void Application::run(){
    while (true){
        showMenu();
        int choice = readNumber("Select action: ", 0, 2);
        if (choice == 0) return;
        try{
            if (choice == 1) generatePassword();
            else if (choice == 2) checkPassword();
        }
        catch (const std::invalid_argument& error){
            std::cout << "Error: " << error.what() << '\n';
        }
    }
}