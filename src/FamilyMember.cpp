#include "FamilyMember.h"
#include <iostream>
#include <sstream>

void FamilyMember::print() const {
    Person::print();
    std::cout << "  relation: " << relation << "\n";
}

std::string FamilyMember::serialize() const {
    std::ostringstream oss;
    oss << Person::serialize() << "|" << relation;
    return oss.str();
}

void FamilyMember::deserialize(const std::vector<std::string>& parts) {
    Person::deserialize(parts);
    if (parts.size() >= 6) relation = parts[5];
}
