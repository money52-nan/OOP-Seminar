// #pragma once

// #include"MemberCoupon"
// #include"DiscountStrategy"
// #include"Customer.h"
// #include"Order.h"

// class MembershipStrategy{
// private:
// MemberCoupon coupon;
// public:
// MembershipStrategy(MemberCoupon& c){
// coupon=c;
// }
// bool IsApplicable(Order& order) override {

//   if(order.get_Customer().get_MemberTier() != coupon.get_RequireTier()){
//   return false;
//   }
//   return true;
// }

// double CalculateDiscount(Order& order) override{
//   if(!IsApplicable(order)){
//   return 0.0;
//   }
//   return order.calculateOriginalTotal() * coupon.get_DiscountPercent() ;
// }

// };
#pragma once
#include "Models.h"
#include "DiscountStrategy.h"
#include "Customer.h"
#include "Order.h"

class MembershipStrategy : public DiscountStrategy
{
private:
  MemberCoupon coupon;

public:
  MembershipStrategy(const MemberCoupon &c) : coupon(c) {}

  bool isApplicable(Order &order) override
  {
    return static_cast<int>(order.get_Customer().get_MemberTier()) >=
           static_cast<int>(coupon.get_RequireTier());
  }

  double calculateDiscount(Order &order) override
  {
    if (!isApplicable(order))
      return 0.0;
    return order.calculateOriginalTotal() * coupon.get_DiscountPercent();
  }
};