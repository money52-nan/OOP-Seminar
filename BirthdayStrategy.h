// #pragma once

// #include"BirthdayCoupon.h"
// #include"Customer.h"
// #include"Order.h"
// #include"DiscountStrategy.h"

// class BirthdayStrategy : public DiscountStrategy{
// protected:
// BirthdayCoupon coupon;
// public:
// BirthdayStrategy(BirthdayCoupon& c){
// coupon =c;
// }
// bool IsApplicable(Order& order) override {
//   if(!order.get_Customer().BirthdayMonth()){
//     return false;
//   }
//   return true;
// }

// double CalculateDiscount(Order& order) override{
// if(!IsApplicable(order)){
//   return 0.0;
// }
// return order.calculateOriginalTotal()*coupon.get_DiscounPercent();
// }
// };
#pragma once
#include <algorithm>
#include "Models.h"
#include "Customer.h"
#include "Order.h"
#include "DiscountStrategy.h"

class BirthdayStrategy : public DiscountStrategy
{
protected:
  BirthdayCoupon coupon;

public:
  BirthdayStrategy(const BirthdayCoupon &c) : coupon(c) {}

  bool isApplicable(Order &order) override
  {
    return order.get_Customer().BirthdayMonth();
  }

  double calculateDiscount(Order &order) override
  {
    if (!isApplicable(order))
      return 0.0;
    double disc = order.calculateOriginalTotal() * coupon.get_DiscounPercent();
    return (coupon.maxCap > 0) ? std::min(disc, coupon.maxCap) : disc;
  }
};