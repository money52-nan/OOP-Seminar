// #include "Models.h"

// #pragma once
#pragma once
#include "Models.h"

class Order;

class DiscountStrategy // Khai báo Interface DiscountStrategy
{
public:
    // Định nghĩa các lớp theo Diagram
    virtual bool isApplicable(Order &order) = 0;
    virtual double calculateDiscount(Order &order) = 0;
    virtual ~DiscountStrategy() = default;
};
