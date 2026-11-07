// #ifndef VOUCHER_STRATEGY_H
// #define VOUCHER_STRATEGY_H

// #include "DiscountStrategy.h"
// #include "Voucher.h"
// #include "Order.h"
// #include <vector>
// #include <algorithm>
// using namespace std;

// class VoucherStrategy : public DiscountStrategy {
// private:
//     vector<const Voucher*> vouchers;

// public:
//     VoucherStrategy() = default;

//     void addVoucher(const Voucher* voucher) {
//         if (voucher != nullptr) {
//             vouchers.push_back(voucher);
//         }
//     }

//     bool isApplicable(const Order& order) const override {
//         double total = order.calculateOriginalTotal();
//         for (const auto* v : vouchers) {
//             if (v && orderTotal >= v->getMinOrderValue()) {
//                 return true;
//             }
//         }
//         return false;
//     }

//     double calculateDiscount(const Order& order) const override {
//         double total = order.calculateOriginalTotal();
//         double maxSaving = 0.0;

//         for (const auto* v : vouchers) {
//             if (v) {
//                 double saving = v->calcSaving(total);
//                 if (saving > maxSaving) {
//                     maxSaving = saving;
//                 }
//             }
//         }
//         return maxSaving;
//     }
// };

// #endif
#ifndef VOUCHER_STRATEGY_H
#define VOUCHER_STRATEGY_H

#include <vector>
#include <algorithm>
#include "DiscountStrategy.h"
#include "Voucher.h"
#include "Order.h"

using namespace std;

class VoucherStrategy : public DiscountStrategy
{
private:
    vector<const Voucher *> vouchers;

public:
    VoucherStrategy() = default;

    void addVoucher(const Voucher *voucher)
    {
        if (voucher != nullptr)
        {
            vouchers.push_back(voucher);
        }
    }

    bool isApplicable(Order &order) override
    {
        double total = order.calculateOriginalTotal();
        for (const auto *v : vouchers)
        {
            if (v && total >= v->getMinOrderValue())
            {
                return true;
            }
        }
        return false;
    }

    double calculateDiscount(Order &order) override
    {
        if (!isApplicable(order))
            return 0.0;
        double total = order.calculateOriginalTotal();
        double maxSaving = 0.0;

        for (const auto *v : vouchers)
        {
            if (v)
            {
                double saving = v->calcSaving(total);
                if (saving > maxSaving)
                {
                    maxSaving = saving;
                }
            }
        }
        return maxSaving;
    }
};

#endif