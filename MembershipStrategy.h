#pragma once

#include"MemberCoupon"
#include"DiscountStrategy"
#include"Customer.h"
#include"Order.h"

class MembershipStrategy{
private:
MemberCoupon coupon;
public:
MembershipStrategy(MemberCoupon& c){
coupon=c;
}
bool IsApplicable(Order& order) override {
  
  if(order.get_Customer().get_MemberTier() != coupon.get_RequireTier()){
  return false;
  }
  return true;  
}

double CalculateDiscount(Order& order) override{
  if(!IsApplicable(order)){
  return 0.0;
  }
  return order.calculateOriginalTotal() * coupon.get_DiscountPercent() ;
}

};
