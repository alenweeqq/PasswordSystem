#include "PasswordGenerator.h"
#include "CharacterSets.h"

std::string PasswordGenerator::buildAlphabet(const PasswordSettings& settings) const{
    std::string alphabet;
    if (settings.useLowercase()) alphabet += CharacterSets::LOWERCASE;
    if (settings.useUppercase()) alphabet += CharacterSets::UPPERCASE;
    if (settings.useDigits()) alphabet += CharacterSets::DIGITS;
    if (settings.useSpecial()) alphabet += CharacterSets::SPECIAL;
    return alphabet;
}

char PasswordGenerator::randomCharacter(const std::string& alphabet){
    std::uniform_int_distribution<std::size_t>distribution(0, alphabet.size() - 1);
    return alphabet[distribution(randomDevice)];
}

bool PasswordGenerator::matchesSettings(const std::string& password, const PasswordSettings& settings) const{
    if (settings.useLowercase() && password.find_first_of(CharacterSets::LOWERCASE) == std::string::npos)   return false;
    if (settings.useUppercase() && password.find_first_of(CharacterSets::UPPERCASE) == std::string::npos)   return false;
    if (settings.useDigits() && password.find_first_of(CharacterSets::DIGITS) == std::string::npos)         return false;
    if (settings.useSpecial() && password.find_first_of(CharacterSets::SPECIAL) == std::string::npos)       return false;
    
    return true;
}

std::string PasswordGenerator::generate(const PasswordSettings& settings){
    std::string alphabet = buildAlphabet(settings);
    std::string password;

    do{
        password.clear();

        for (std::size_t i = 0; i < settings.getLength(); ++i){
            password += randomCharacter(alphabet);
        }

    } while (!matchesSettings(password, settings));

    return password;
}