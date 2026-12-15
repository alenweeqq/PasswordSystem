#pragma once

#include <string>
#include <random>
#include "PasswordSettings.h"

class PasswordGenerator{
private:
    std::random_device randomDevice;
    std::string buildAlphabet(const PasswordSettings& settings) const;
    char randomCharacter(const std::string& alphabet);
    bool matchesSettings(const std::string& password, const PasswordSettings& settings) const;

public:
    std::string generate(const PasswordSettings& settings);
};