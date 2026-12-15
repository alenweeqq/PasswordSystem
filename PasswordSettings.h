#pragma once

#include <cstddef>

class PasswordSettings{
private:
    std::size_t length;
    bool lowercase;
    bool uppercase;
    bool digits;
    bool special;
    void validate() const;

public:
    PasswordSettings(
        std::size_t length = 16,
        bool lowercase = true,
        bool uppercase = true,
        bool digits = true,
        bool special = true
    );

    std::size_t getLength() const;

    bool useLowercase() const;
    bool useUppercase() const;
    bool useDigits() const;
    bool useSpecial() const;
};