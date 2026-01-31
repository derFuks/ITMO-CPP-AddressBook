#include "Classmate.h"
#include <iostream>
#include <sstream>

void Classmate::print() const {
    Person::print();
    std::cout << "  university: " << university << "\n";
    std::cout << "  group: " << group << "\n";
}

std::string Classmate::serialize() const {
    std::ostringstream oss;
    oss << Person::serialize() << "|" << university << "|" << group;
    return oss.str();
}

void Classmate::deserialize(const std::vector<std::string>& parts) {
    Person::deserialize(parts);
    if (parts.size() >= 7) {
        university = parts[5];
        group = parts[6];
    }
}
