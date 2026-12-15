#pragma once
#include <string>
#include <iostream>

enum Status {
    borrowed,
    bookshelf
};

class Book {
public:
    std::string author;
    std::string category;
    int pages;
    Status status;
    Book(std::string a, std::string c,int p,Status s);
};
std::ostream& operator<<(std::ostream& out ,const Book& book);
