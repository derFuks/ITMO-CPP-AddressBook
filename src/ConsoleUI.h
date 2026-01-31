#pragma once
#include <string>
#include "AddressBook.h"

class ConsoleUI {
public:
    ConsoleUI(AddressBook& book, std::string filePath);

    void run();

private:
    AddressBook& book;
    std::string filePath;

    void printMenu() const;

    void addFamily();
    void addColleague();
    void addClassmate();
    void addTeacher();

    // ввод общих полей
    void fillBase(Person& p);
    void fillPhones(Person& p);

    static std::string readLine(const std::string& prompt);
};
