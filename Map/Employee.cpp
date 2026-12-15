#include "Employee.h"

Employee::Employee(std::string n, std::string p, int a):name(n),position(p),age(a) {};

std::ostream& operator<<(std::ostream& out ,const Employee& e) {   
    out << e.name << ", " << e.position<< ", " << e.age;
    return out;
}
