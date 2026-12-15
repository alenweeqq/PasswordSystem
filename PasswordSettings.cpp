#include "PasswordSettings.h"

#include <stdexcept>

PasswordSettings::PasswordSettings(
    std::size_t length,
    bool lowercase,
    bool uppercase,
    bool digits,
    bool special) : length(length), lowercase(lowercase), uppercase(uppercase), digits(digits), special(special){
    validate();
}

void PasswordSettings::validate() const{
    if (length == 0 || length > 128) throw std::invalid_argument("Password length must be between 1 and 1024" );
    if (!lowercase && !uppercase && !digits && !special) throw std::invalid_argument("At least one character group must be selected");
    std::size_t groupCount = lowercase + uppercase + digits + special;
    if (length < groupCount) throw std::invalid_argument("Password length is less than the number of selected groups");
}

std::size_t PasswordSettings::getLength() const{
    return length;
}

bool PasswordSettings::useLowercase() const{
    return lowercase;
}

bool PasswordSettings::useUppercase() const{
    return uppercase;
}

bool PasswordSettings::useDigits() const{
    return digits;
}

bool PasswordSettings::useSpecial() const{
    return special;
}