#pragma once
#include <string>

enum class PhoneType {
    Personal,
    Work
};

struct Phone {
    std::string number;
    PhoneType type = PhoneType::Personal;

    std::string typeToString() const;
    static PhoneType stringToType(const std::string& s);

    std::string serialize() const;         // "Personal:+7999..."
    static Phone deserialize(const std::string& s);
};
