#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Person.h"

class AddressBook {
public:
    void add(std::unique_ptr<Person> p);
    void list() const;

    bool saveToFile(const std::string& path) const;
    bool loadFromFile(const std::string& path);

private:
    std::vector<std::unique_ptr<Person>> people;

    static std::vector<std::string> split(const std::string& s, char delim);
    static std::unique_ptr<Person> createByType(const std::string& type);
};
