#ifndef BOOKRENTALSYSTEM_H
#define BOOKRENTALSYSTEM_H

#include <vector>
#include <string>

#include "Book.h"
#include "Member.h"
#include "Rental.h"

class BookRentalSystem
{
public:
    BookRentalSystem();

    // file I/O
    void loadFromFile(const std::string &filename);
    void saveToFile(const std::string &filename) const;

    // accessors
    const std::vector<Book>   &getBooks() const   { return books; }
    const std::vector<Member> &getMembers() const { return members; }
    const std::vector<Rental> &getRentals() const { return rentals; }

    // operations - add
    Book   addBook(const std::string &title, const std::string &author, int stock, double price);
    Member addMember(const std::string &name, const std::string &phone);
    Rental addRental(int bookId, int memberId, const std::string &date);

    // operations - update/delete
    bool   updateBook(int id, const std::string &title, const std::string &author, int stock, double price);
    bool   deleteBook(int id);

    bool   updateMember(int id, const std::string &name, const std::string &phone);
    bool   deleteMember(int id);

    bool   markRentalReturned(int rentalId);

private:
    std::vector<Book>   books;
    std::vector<Member> members;
    std::vector<Rental> rentals;

    int nextBookId;
    int nextMemberId;
    int nextRentalId;

    int findBookIndexById(int id) const;
    int findMemberIndexById(int id) const;
    int findRentalIndexById(int id) const;
};

#endif // BOOKRENTALSYSTEM_H
