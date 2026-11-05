#pragma once

#include"BirthdayCoupon.h"
#include"Customer"
#include"Order.h"
#include"DiscountStrategy"

class BirthdayStrategy : public DiscountStrategy{
protected:
BirthdayCoupon coupon;
public:
bool IsApplicable(Order& order) override {
  if(!IsBirthdayMonth(order)){
    return false;
  }
  return true;
};

double CalculateDiscount(Order& order){
if(!IsApplicable(order)){
  return 0.0;
}
return order.get_SubTotal()*coupon.get_DiscounPercent()  
}
};







#endif
