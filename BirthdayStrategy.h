#pragma once

class BirthdayStrategy{
protected:
BirthdayCoupon coupon;
public:
bool IsApplicable(Order& order){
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







#endif
