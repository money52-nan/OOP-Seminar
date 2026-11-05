#pragma once

class MembershipStrategy{
private:
MemberCoupon coupon;
public:
MemberCoupon get_MemberCoupon(){
  return coupon;
}
bool IsApplicable(Order& order) override {
  
  if(oder.get_MemberTier() != coupon.get_MemberTier()){
  return false;
  }
  return true;  
}

double CalculateDiscount(Order& order) override{
  if(IsApplicable()){
  return getSubTotal() * coupon.get_DiscountPercent()* 
  }
  return 0.0;
}

};
#endif
