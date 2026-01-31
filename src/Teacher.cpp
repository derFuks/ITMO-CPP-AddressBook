#include "Teacher.h"
#include <iostream>
#include <sstream>

void Teacher::print() const {
    Person::print();
    std::cout << "  department: " << department << "\n";
    std::cout << "  subject: " << subject << "\n";
}

std::string Teacher::serialize() const {
    std::ostringstream oss;
    oss << Person::serialize() << "|" << department << "|" << subject;
    return oss.str();
}

void Teacher::deserialize(const std::vector<std::string>& parts) {
    Person::deserialize(parts);
    if (parts.size() >= 7) {
        department = parts[5];
        subject = parts[6];
    }
}
