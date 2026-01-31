#pragma once
#include "Person.h"

class Classmate : public Person {
public:
    std::string university;
    std::string group;

    std::string getType() const override { return "Classmate"; }
    void print() const override;
    std::string serialize() const override;
    void deserialize(const std::vector<std::string>& parts) override;
};
