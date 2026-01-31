#include "Colleague.h"
#include <iostream>
#include <sstream>

void Colleague::print() const {
    Person::print();
    std::cout << "  company: " << company << "\n";
    std::cout << "  position: " << position << "\n";
}

std::string Colleague::serialize() const {
    std::ostringstream oss;
    oss << Person::serialize() << "|" << company << "|" << position;
    return oss.str();
}

void Colleague::deserialize(const std::vector<std::string>& parts) {
    Person::deserialize(parts);
    if (parts.size() >= 7) {
        company = parts[5];
        position = parts[6];
    }
}
