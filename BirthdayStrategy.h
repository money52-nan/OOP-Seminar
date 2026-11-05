#pragma once

#include"BirthdayCoupon.h"
#include"Customer.h"
#include"Order.h"
#include"DiscountStrategy.h"

class BirthdayStrategy : public DiscountStrategy{
protected:
BirthdayCoupon coupon;
public:
BirthdayStrategy(BirthdayCoupon& c){
coupon =c;
}
bool IsApplicable(Order& order) override {
  if(!order.get_Customer().BirthdayMonth()){
    return false;
  }
  return true;
}

double CalculateDiscount(Order& order) override{
if(!IsApplicable(order)){
  return 0.0;
}
return order.calculateOriginalTotal()*coupon.get_DiscounPercent();
}
};







#endif
