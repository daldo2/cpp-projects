#include "Book.h"

Book::Book(std::string a, std::string c,int p,Status s):author(a),category(c),pages(p),status(s){}

std::ostream& operator<<(std::ostream& out ,const Book& book) {
    out << book.author << ", " << book.category<< ", " << book.pages<< ", ";
    if (book.status ==borrowed) {
        out << "borrowed";
    }
    else {
        out << "on the bookshelf";
    }
    return out;
}
