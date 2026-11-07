#ifndef FIXED_VOUCHER_H
#define FIXED_VOUCHER_H
#include "Voucher.h"
using namespace std;
class FixedVoucher : public Voucher
{
private:
    double fixedAmount;

public:
    FixedVoucher(const string &code, double minOrderValue, double fixedAmount)
        : Voucher(code, minOrderValue), fixedAmount(fixedAmount) {}

    double calcSaving(double total) const override
    {
        if (total < minOrderValue)
        {
            return 0.0;
        }
        return (fixedAmount > total) ? total : fixedAmount;
    }
};

#endif
