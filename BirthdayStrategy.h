#pragma once

class BirthdayStrategy{
protected:
BirthdayCoupon coupon;
public:
bool IsApplicable(Order& order){
  if(!order.IsBirthdayMonth()){
    return false;
  }
  return true;
};

double CalculateDiscount(){
if(!IsApplicable()){
  return 0.0;
}
return order.get_SubTotal()*coupon.get_DiscounPercent()  
}
};







#endif
