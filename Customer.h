// #ifndef CUSTOMER_H
// #define CUSTOMER_H

// #include <iostream>
// #include <string>
// #include <sstream>

// using namespace std;

// class Customer {
// private:
//     string name;
//     string datebirth;
//     MemberTier tier;

// public:
//     Customer(string name, string datebirth, MemberTier tier) : name(name), datebirth(datebirth), tier(tier) {}

//     string getName() const { return name; }
//     string getDatebirth() const { return datebirth; }
//     MemberTier getTier() const { return tier; }

//     bool isBirthdayMonth(int currentMonth) const {
//         stringstream ss(datebirth);
//         string day, month, year;

//         getline(ss, day, '/');
//         getline(ss, month, '/');
//         getline(ss, year);

//         if (!month.empty()) {
//             try {
//                 int birthMonth = stoi(month);
//                 return birthMonth == currentMonth;
//             } catch (const exception& e) {
//                 cout << "Loi: Dinh dang ngay sinh khong hop le!" << endl;
//                 return false;
//             }
//         }
//         return false;
//     }
// };
// #endif
#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <iostream>
#include <string>
#include <sstream>
#include <ctime>
#include "Models.h"

using namespace std;

class Customer
{
private:
    string name;
    string datebirth; // Định dạng "dd/mm/yyyy"
    MemberTier tier;

public:
    Customer(string name = "", string datebirth = "01/01/2000", MemberTier tier = MemberTier::BRONZE)
        : name(name), datebirth(datebirth), tier(tier) {}

    string getName() const { return name; }
    string getDatebirth() const { return datebirth; }
    MemberTier getTier() const { return tier; }
    MemberTier get_MemberTier() const { return tier; } // Tương thích với MembershipStrategy.h

    bool isBirthdayMonth(int currentMonth) const
    {
        stringstream ss(datebirth);
        string day, month, year;
        getline(ss, day, '/');
        getline(ss, month, '/');
        getline(ss, year);

        if (!month.empty())
        {
            try
            {
                int birthMonth = stoi(month);
                return birthMonth == currentMonth;
            }
            catch (const exception &)
            {
                cout << "Loi: Dinh dang ngay sinh khong hop le!" << endl;
                return false;
            }
        }
        return false;
    }

    // Quá tải hàm không tham số để tương thích với BirthdayStrategy.h
    bool BirthdayMonth() const
    {
        time_t now = time(nullptr);
        tm *today = localtime(&now);
        return isBirthdayMonth(today->tm_mon + 1);
    }
};
#endif