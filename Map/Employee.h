#pragma once
#include <string>
#include <iostream>

class Employee {
public:
    std::string name;
    std::string position;
    int age;
    Employee(std::string n, std::string p, int a);
};
std::ostream& operator<<(std::ostream& out ,const Employee& e);
