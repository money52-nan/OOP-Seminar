#pragma once
#include "Models.h"

class Order;

class DiscountStrategy
{
public:

    virtual bool isApplicable(Order &order) = 0;
    virtual double calculateDiscount(Order &order) = 0;
    
    virtual ~DiscountStrategy() = default;
};
