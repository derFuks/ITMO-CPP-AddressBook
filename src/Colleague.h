#pragma once
#include "Person.h"

class Colleague : public Person {
public:
    std::string company;
    std::string position;

    std::string getType() const override { return "Colleague"; }
    void print() const override;
    std::string serialize() const override;
    void deserialize(const std::vector<std::string>& parts) override;
};
