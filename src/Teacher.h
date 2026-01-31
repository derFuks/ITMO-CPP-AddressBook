#pragma once
#include "Person.h"

class Teacher : public Person {
public:
    std::string department;
    std::string subject;

    std::string getType() const override { return "Teacher"; }
    void print() const override;
    std::string serialize() const override;
    void deserialize(const std::vector<std::string>& parts) override;
};
