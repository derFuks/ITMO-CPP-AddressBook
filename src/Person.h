#pragma once
#include <string>
#include <vector>
#include "Phone.h"

class Person {
public:
    virtual ~Person() = default;

    std::string fullName;
    std::string email;
    std::string profession;
    // композиция: телефоны живут внутри Person
    std::vector<Phone> phones;

    virtual std::string getType() const = 0;

    virtual void print() const;
    virtual std::string serialize() const;     // одна строка в файл
    virtual void deserialize(const std::vector<std::string>& parts);

protected:
    // вспомогалка. Телефоны в строку и обратно
    std::string phonesToString() const;
    void phonesFromString(const std::string& s);
};
