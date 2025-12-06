#ifndef RENTAL_H
#define RENTAL_H

#include <string>

struct Rental {
    int rentalId;
    int bookId;
    int memberId;
    std::string date; // dd-mm-yyyy
    bool returned;

    Rental() : rentalId(0), bookId(0), memberId(0), returned(false) {}
    Rental(int rid, int bid, int mid, const std::string &d, bool ret)
        : rentalId(rid), bookId(bid), memberId(mid), date(d), returned(ret) {}
};

#endif // RENTAL_H
