#pragma once
#include <string>
#include <iostream>

class Employee {
public:
    std::string name;
    std::string position;
    int age;
    Employee(std::string n, std::string p, int a):name(n),position(p),age(a) {}
};
std::ostream& operator<<(std::ostream& out ,const Employee& e) {   // BŁĄD: definicja funkcji w .h bez "inline" -> "multiple definition" przy linkowaniu, gdy 2 pliki .cpp dołączą ten header. Dodaj inline na początku.
    out << e.name << ", " << e.position<< ", " << e.age;
    return out;
}
