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