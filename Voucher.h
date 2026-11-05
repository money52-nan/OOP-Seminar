#ifndef VOUCHER_H
#define VOUCHER_H
using namespace std;
#include <string>

class Voucher {
protected:
    string code;
    double minOrderValue;

public:
    Voucher(const string& code = "", double minOrderValue = 0.0)
        : code(code), minOrderValue(minOrderValue) {}

    virtual ~Voucher() = default;

    string getCode() const { return code; }
    double getMinOrderValue() const { return minOrderValue; }

    virtual double calcSaving(double total) const = 0;
};

#endif 

