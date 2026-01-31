#include "Person.h"
#include <iostream>
#include <sstream>

void Person::print() const {
    std::cout << "[" << getType() << "] " << fullName << "\n";
    std::cout << "  email: " << email << "\n";
    std::cout << "  profession: " << profession << "\n";
    std::cout << "  phones: " << phonesToString() << "\n";
}

std::string Person::phonesToString() const {
    std::ostringstream oss;
    for (size_t i = 0; i < phones.size(); i++) {
        if (i) oss << ";";
        oss << phones[i].serialize();
    }
    return oss.str();
}

void Person::phonesFromString(const std::string& s) {
    phones.clear();
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, ';')) {
        if (!item.empty()) phones.push_back(Phone::deserialize(item));
    }
}

std::string Person::serialize() const {
    std::ostringstream oss;
    oss << getType() << "|" << fullName << "|" << email << "|" << profession << "|" << phonesToString();
    return oss.str();
}

void Person::deserialize(const std::vector<std::string>& parts) {
    if (parts.size() < 5) return;
    fullName = parts[1];
    email = parts[2];
    profession = parts[3];
    phonesFromString(parts[4]);
}
