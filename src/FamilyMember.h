#pragma once
#include "Person.h"

class FamilyMember : public Person {
public:
    std::string relation; // мама/папа/брат...

    std::string getType() const override { return "FamilyMember"; }
    void print() const override;
    std::string serialize() const override;
    void deserialize(const std::vector<std::string>& parts) override;
};
