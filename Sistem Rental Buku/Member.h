#ifndef MEMBER_H
#define MEMBER_H

#include <string>

struct Member {
    int id;
    std::string name;
    std::string phone;

    Member() : id(0) {}
    Member(int id_, const std::string &n, const std::string &p)
        : id(id_), name(n), phone(p) {}
};

#endif // MEMBER_H
