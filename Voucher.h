#ifndef VOUCHER_H
#define VOUCHER_H
using namespace std;
#include <string>

class Voucher {
protected:
    string code;
    double minOrderValue;

public:
    Voucher(const std::string& code = "", double minOrderValue = 0.0)
        : code(code), minOrderValue(minOrderValue) {}

    virtual ~Voucher() = default;

    std::string getCode() const { return code; }
    double getMinOrderValue() const { return minOrderValue; }

    // Hàm ảo thuần túy khớp với Class Diagram
    virtual double calcSaving(double orderTotal) const = 0;
};

#endif // VOUCHER_H
