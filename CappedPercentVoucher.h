#ifndef CAPPED_PERCENT_VOUCHER_H
#define CAPPED_PERCENT_VOUCHER_H
#include "Voucher.h"
#include <algorithm>
using namespace std;

class CappedPercentVoucher : public Voucher
{
private:
    double percentX;
    double maxCapY;

public:
    CappedPercentVoucher(const string &code, double minOrderValue, double percentX, double maxCapY)
        : Voucher(code, minOrderValue), percentX(percentX), maxCapY(maxCapY) {}

    double calcSaving(double total) const override
    {
        if (total < minOrderValue)
        {
            return 0.0;
        }
        double calculatedDiscount = total * percentX;
        return min(calculatedDiscount, maxCapY);
    }
};

#endif
