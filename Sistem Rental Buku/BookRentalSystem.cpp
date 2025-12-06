#include "BookRentalSystem.h"

#include <fstream>
#include <sstream>
#include <algorithm>

BookRentalSystem::BookRentalSystem()
    : nextBookId(1), nextMemberId(1), nextRentalId(1)
{
}

static std::vector<std::string> split(const std::string &s, char delim)
{
    std::vector<std::string> parts;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, delim)) {
        parts.push_back(item);
    }
    return parts;
}

int BookRentalSystem::findBookIndexById(int id) const
{
    for (size_t i = 0; i < books.size(); ++i)
        if (books[i].id == id) return static_cast<int>(i);
    return -1;
}

int BookRentalSystem::findMemberIndexById(int id) const
{
    for (size_t i = 0; i < members.size(); ++i)
        if (members[i].id == id) return static_cast<int>(i);
    return -1;
}

int BookRentalSystem::findRentalIndexById(int id) const
{
    for (size_t i = 0; i < rentals.size(); ++i)
        if (rentals[i].rentalId == id) return static_cast<int>(i);
    return -1;
}

void BookRentalSystem::loadFromFile(const std::string &filename)
{
    std::ifstream in(filename.c_str());
    if (!in) {
        // file belum ada, pakai data kosong
        return;
    }

    books.clear();
    members.clear();
    rentals.clear();
    nextBookId = nextMemberId = nextRentalId = 1;

    std::string line;
    std::string section;

    while (std::getline(in, line)) {
        if (line.empty()) continue;

        if (line == "[BOOKS]" || line == "[MEMBERS]" || line == "[RENTALS]") {
            section = line;
            continue;
        }

        std::vector<std::string> p = split(line, '|');

        if (section == "[BOOKS]") {
            if (p.size() < 5) continue;
            int id = std::stoi(p[0]);
            std::string title  = p[1];
            std::string author = p[2];
            int stock          = std::stoi(p[3]);
            double price       = std::stod(p[4]);
            books.push_back(Book(id, title, author, stock, price));
            if (id >= nextBookId) nextBookId = id + 1;
        }
        else if (section == "[MEMBERS]") {
            if (p.size() < 3) continue;
            int id = std::stoi(p[0]);
            std::string name  = p[1];
            std::string phone = p[2];
            members.push_back(Member(id, name, phone));
            if (id >= nextMemberId) nextMemberId = id + 1;
        }
        else if (section == "[RENTALS]") {
            if (p.size() < 5) continue;
            int rid = std::stoi(p[0]);
            int bid = std::stoi(p[1]);
            int mid = std::stoi(p[2]);
            std::string date = p[3];
            bool returned    = (p[4] == "1");
            rentals.push_back(Rental(rid, bid, mid, date, returned));
            if (rid >= nextRentalId) nextRentalId = rid + 1;
        }
    }
}

void BookRentalSystem::saveToFile(const std::string &filename) const
{
    std::ofstream out(filename.c_str());
    if (!out) return;

    out << "[BOOKS]\n";
    for (const Book &b : books) {
        out << b.id << "|" << b.title << "|" << b.author << "|"
            << b.stock << "|" << b.price << "\n";
    }

    out << "\n[MEMBERS]\n";
    for (const Member &m : members) {
        out << m.id << "|" << m.name << "|" << m.phone << "\n";
    }

    out << "\n[RENTALS]\n";
    for (const Rental &r : rentals) {
        out << r.rentalId << "|" << r.bookId << "|" << r.memberId
            << "|" << r.date << "|" << (r.returned ? "1" : "0") << "\n";
    }
}

Book BookRentalSystem::addBook(const std::string &title, const std::string &author,
                               int stock, double price)
{
    Book b(nextBookId++, title, author, stock, price);
    books.push_back(b);
    return b;
}

Member BookRentalSystem::addMember(const std::string &name, const std::string &phone)
{
    Member m(nextMemberId++, name, phone);
    members.push_back(m);
    return m;
}

Rental BookRentalSystem::addRental(int bookId, int memberId, const std::string &date)
{
    int bidx = findBookIndexById(bookId);
    if (bidx == -1) {
        return Rental();
    }
    if (books[bidx].stock <= 0) {
        return Rental();
    }
    int midx = findMemberIndexById(memberId);
    if (midx == -1) {
        return Rental();
    }

    books[bidx].stock -= 1;

    Rental r(nextRentalId++, bookId, memberId, date, false);
    rentals.push_back(r);
    return r;
}

bool BookRentalSystem::updateBook(int id, const std::string &title,
                                  const std::string &author,
                                  int stock, double price)
{
    int idx = findBookIndexById(id);
    if (idx == -1) return false;
    books[idx].title  = title;
    books[idx].author = author;
    books[idx].stock  = stock;
    books[idx].price  = price;
    return true;
}

bool BookRentalSystem::deleteBook(int id)
{
    // Jangan hapus jika ada rental yang memakai buku ini
    for (const Rental &r : rentals) {
        if (r.bookId == id) {
            return false;
        }
    }
    auto it = std::remove_if(books.begin(), books.end(),
                             [id](const Book &b){ return b.id == id; });
    if (it == books.end()) return false;
    books.erase(it, books.end());
    return true;
}

bool BookRentalSystem::updateMember(int id, const std::string &name,
                                    const std::string &phone)
{
    int idx = findMemberIndexById(id);
    if (idx == -1) return false;
    members[idx].name  = name;
    members[idx].phone = phone;
    return true;
}

bool BookRentalSystem::deleteMember(int id)
{
    // Jangan hapus jika ada rental yang memakai member ini
    for (const Rental &r : rentals) {
        if (r.memberId == id) {
            return false;
        }
    }
    auto it = std::remove_if(members.begin(), members.end(),
                             [id](const Member &m){ return m.id == id; });
    if (it == members.end()) return false;
    members.erase(it, members.end());
    return true;
}

bool BookRentalSystem::markRentalReturned(int rentalId)
{
    int ridx = findRentalIndexById(rentalId);
    if (ridx == -1) return false;

    Rental &r = rentals[ridx];
    if (r.returned) return false;

    int bidx = findBookIndexById(r.bookId);
    if (bidx != -1) {
        books[bidx].stock += 1;
    }
    r.returned = true;
    return true;
}
