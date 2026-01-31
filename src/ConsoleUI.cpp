#include "ConsoleUI.h"
#include "FamilyMember.h"
#include "Colleague.h"
#include "Classmate.h"
#include "Teacher.h"
#include <iostream>

ConsoleUI::ConsoleUI(AddressBook& b, std::string fp)
    : book(b), filePath(std::move(fp)) {}

std::string ConsoleUI::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

void ConsoleUI::printMenu() const {
    std::cout << "\n===== Адресная книга =====\n"
              << "1) Показать всех\n"
              << "2) Добавить: семья\n"
              << "3) Добавить: коллега\n"
              << "4) Добавить: сокурсник\n"
              << "5) Добавить: препод\n"
              << "6) Сохранить\n"
              << "7) Загрузить\n"
              << "0) Выход\n";
}

void ConsoleUI::fillBase(Person& p) {
    p.fullName = readLine("ФИО: ");
    p.email = readLine("Email: ");
    p.profession = readLine("Профессия/роль: ");
}

void ConsoleUI::fillPhones(Person& p) {
    // вводим пачкой
    auto n = readLine("Сколько телефонов? ");
    int cnt = 0;
    try { cnt = std::stoi(n); } catch (...) { cnt = 0; }

    for (int i = 0; i < cnt; i++) {
        Phone ph;
        ph.number = readLine("  Телефон: ");
        auto t = readLine("  Тип (1=личный, 2=рабочий): ");
        ph.type = (t == "2") ? PhoneType::Work : PhoneType::Personal;
        p.phones.push_back(ph);
    }
}

void ConsoleUI::addFamily() {
    auto p = std::make_unique<FamilyMember>();
    fillBase(*p);
    fillPhones(*p);
    p->relation = readLine("Кто он вам? (мама/брат/...): ");
    book.add(std::move(p));
}

void ConsoleUI::addColleague() {
    auto p = std::make_unique<Colleague>();
    fillBase(*p);
    fillPhones(*p);
    p->company = readLine("Компания: ");
    p->position = readLine("Должность: ");
    book.add(std::move(p));
}

void ConsoleUI::addClassmate() {
    auto p = std::make_unique<Classmate>();
    fillBase(*p);
    fillPhones(*p);
    p->university = readLine("ВУЗ: ");
    p->group = readLine("Группа: ");
    book.add(std::move(p));
}

void ConsoleUI::addTeacher() {
    auto p = std::make_unique<Teacher>();
    fillBase(*p);
    fillPhones(*p);
    p->department = readLine("Кафедра: ");
    p->subject = readLine("Предмет: ");
    book.add(std::move(p));
}

void ConsoleUI::run() {
    // при старте пробуем загрузиться
    book.loadFromFile(filePath);

    while (true) {
        printMenu();
        auto cmd = readLine("Команда: ");

        if (cmd == "1") book.list();
        else if (cmd == "2") addFamily();
        else if (cmd == "3") addColleague();
        else if (cmd == "4") addClassmate();
        else if (cmd == "5") addTeacher();
        else if (cmd == "6") {
            if (book.saveToFile(filePath)) std::cout << "Ок, сохранил.\n";
            else std::cout << "Не сохранил, что-то пошло не так.\n";
        }
        else if (cmd == "7") {
            if (book.loadFromFile(filePath)) std::cout << "Ок, загрузил.\n";
            else std::cout << "Не загрузил, файла нет или доступов нет.\n";
        }
        else if (cmd == "0") {
            // на выходе сохраняю, чтобы не плакать потом
            book.saveToFile(filePath);
            break;
        } else {
            std::cout << "Не понял. Введи норм цифру из меню.\n";
        }
    }
}
