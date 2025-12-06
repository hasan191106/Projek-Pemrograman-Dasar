#ifndef BOOK_H
#define BOOK_H

#include <string>

struct Book {
    int id;
    std::string title;
    std::string author;
    int stock;
    double price;

    Book() : id(0), stock(0), price(0.0) {}
    Book(int id_, const std::string &t, const std::string &a, int s, double p)
        : id(id_), title(t), author(a), stock(s), price(p) {}
};

#endif // BOOK_H
