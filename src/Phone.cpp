#include "Phone.h"

std::string Phone::typeToString() const {
    return (type == PhoneType::Work) ? "Work" : "Personal";
}

PhoneType Phone::stringToType(const std::string& s) {
    if (s == "Work") return PhoneType::Work;
    return PhoneType::Personal; // дефолт
}

std::string Phone::serialize() const {
    return typeToString() + ":" + number;
}

Phone Phone::deserialize(const std::string& s) {
    Phone p;
    auto pos = s.find(':');
    if (pos == std::string::npos) {
        // костыль: считаем что это просто номер
        p.number = s;
        p.type = PhoneType::Personal;
        return p;
    }
    p.type = stringToType(s.substr(0, pos));
    p.number = s.substr(pos + 1);
    return p;
}
