#include "AddressBook.h"
#include "FamilyMember.h"
#include "Colleague.h"
#include "Classmate.h"
#include "Teacher.h"

#include <fstream>
#include <iostream>

void AddressBook::add(std::unique_ptr<Person> p) {
    people.push_back(std::move(p));
}

void AddressBook::list() const {
    if (people.empty()) {
        std::cout << "Пусто. Тут пока никого нет.\n";
        return;
    }
    for (size_t i = 0; i < people.size(); i++) {
        std::cout << "---- #" << (i + 1) << " ----\n";
        people[i]->print();
    }
}

std::vector<std::string> AddressBook::split(const std::string& s, char delim) {
    std::vector<std::string> out;
    std::string cur;
    for (char c : s) {
        if (c == delim) {
            out.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(c);
        }
    }
    out.push_back(cur);
    return out;
}

std::unique_ptr<Person> AddressBook::createByType(const std::string& type) {
    if (type == "FamilyMember") return std::make_unique<FamilyMember>();
    if (type == "Colleague") return std::make_unique<Colleague>();
    if (type == "Classmate") return std::make_unique<Classmate>();
    if (type == "Teacher") return std::make_unique<Teacher>();
    return nullptr; // неизвестный тип. бывает
}

bool AddressBook::saveToFile(const std::string& path) const {
    std::ofstream out(path);
    if (!out.is_open()) return false;

    for (const auto& p : people) {
        out << p->serialize() << "\n";
    }
    return true;
}

bool AddressBook::loadFromFile(const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) return false;

    people.clear();

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;

        auto parts = split(line, '|');
        if (parts.empty()) continue;

        auto p = createByType(parts[0]);
        if (!p) continue; // кривизну в файле пропускаю, чтобы не падать

        p->deserialize(parts);
        people.push_back(std::move(p));
    }
    return true;
}
