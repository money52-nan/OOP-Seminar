// #include "Models.h"

// #pragma once

// class DiscountStrategy // Khai báo Interface DiscountStrategy
// {
//     public:
//     // Định nghĩa các lớp theo Diagram
//         virtual bool isApplicable(Order& order) = 0;
//         virtual double calculateDiscount(Order& order) = 0;
//         virtual ~DiscountStrategy() = default;
// };
#pragma once
#include "Models.h"

class Order; // Khai báo trước để tránh lỗi vòng lặp include với Order.h

class DiscountStrategy
{
public:
    virtual bool isApplicable(Order &order) = 0;
    virtual double calculateDiscount(Order &order) = 0;
    virtual ~DiscountStrategy() = default;
};