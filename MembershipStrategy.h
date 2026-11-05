#pragma once

class MembershipStrategy{
private:
MemberCoupon coupon;
public:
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
  return order.get_SubTotal() * coupon.get_DiscountPercent() ;
}

};
#endif
