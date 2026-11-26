// #include "Models.h"
// #include "DiscountStrategy.h"
// #include "Order.h"
// #include "OrderItem.h"

// using namespace std;

// #pragma once

// class ProductDeal
// {
//     private:
//         string dealId;
//         int buyX;
//         int freeY;
//         double discountPercent;
//     public:
//         ProductDeal(string id, int x, int y, double percent)
//         {
//             dealId = id;
//             buyX = x;
//             freeY = y;
//             discountPercent = percent;
//         }

//         int getbuyX()
//         {
//             return buyX;
//         }

//         int getfreeY()
//         {
//             return freeY;
//         }

//         double getdiscountPercent()
//         {
//             return discountPercent;
//         }
// };

// class ProductDealStrategy : public DiscountStrategy
// {
//     private:
//         ProductDeal deal;
//     public:
//         ProductDealStrategy(const ProductDeal& id) : deal(id) {}

//         bool isApplicable(Order& order) override;
//         double calculateDiscount(Order& order) override;
// };

// bool ProductDealStrategy::isApplicable(Order& order)
// {
//     // Mua X tặng Y thì X > Y giùm cái nha
//     int X = deal.getbuyX();
//     int Y = deal.getfreeY();

//     vector<OrderItem> items = order.getItems(); // Lấy danh sách đơn hàng trong giỏ hàng

//     for(int i = 0; i < items.size(); ++i) // Duyệt qua danh sách giỏ hàng
//     {
//         int cnt = 0;
//         for(int j = 0; j < items.size(); ++j)
//         {
//             if(items[i].getProduct().getId() == items[j].getProduct().getId()) // Kiểm tra id của sản phẩm có trùng nhau không
//             {
//                 cnt = cnt + items[j].getQuantity();
//             }
//         }

//         if(cnt >= X)
//         {
//             return true; // Tức là có một món hàng nào đó mà số lượng lớn hơn X
//         }
//     }

//     return false;
// }

// double ProductDealStrategy::calculateDiscount(Order& order)
// {
//     if (!isApplicable(order))
//         return 0.0;

//     int X = deal.getbuyX();
//     int Y = deal.getfreeY();

//     vector<OrderItem> items = order.getItems();
//     vector<pair<Product, int>> SanPham_SoLuong;

//     for (int i = 0; i < items.size(); i++)
//     {
//         bool found = false;

//         for (int j = 0; j < SanPham_SoLuong.size(); j++) // Kiểm tra xem sản phẩm đã nằm trong pair chưa
//         {
//             if (items[i].getProduct().getId() == SanPham_SoLuong[j].first.getId()) // Nếu nằm trong pair thì cộng dồn số lượng đơn hàng đó
//             {
//                 SanPham_SoLuong[j].second += items[i].getQuantity();
//                 found = true;
//                 break;
//             }
//         }

//         if (!found) // Nếu chưa thì thêm vào
//         {
//             SanPham_SoLuong.push_back(make_pair(items[i].getProduct(),items[i].getQuantity()));
//         }
//     }

//     double totalDiscount = 0.0;

//     for (int i = 0; i < SanPham_SoLuong.size(); i++)
//     {
//         int quantity = SanPham_SoLuong[i].second;
//         double price = SanPham_SoLuong[i].first.getBasePrice();

//         int giftQuantity = (quantity / X) * Y;

//         if (giftQuantity > quantity) // Giả sử số món được tặng nhiều hơn số món trong giỏ
//             giftQuantity = quantity;

//         totalDiscount += giftQuantity * price;
//     }

//     return totalDiscount;
// }

#pragma once
#include <vector>
#include <utility>
#include "Models.h"
#include "DiscountStrategy.h"
#include "Order.h"
#include "OrderItem.h"

using namespace std;

class ProductDealStrategy : public DiscountStrategy
{
private:
    ProductDeal deal;

public:
    ProductDealStrategy(const ProductDeal &d) : deal(d) {}

    bool isApplicable(Order &order) override
    {
        int X = deal.getbuyX();
        int Y = deal.getfreeY();

        if (X <= 0 || Y <= 0 || Y >= X)
            return false;

        const vector<OrderItem> &items = order.getItems();
        for (size_t i = 0; i < items.size(); ++i)
        {
            int cnt = 0;
            for (size_t j = 0; j < items.size(); ++j)
            {
                if (items[i].getProduct().getId() == items[j].getProduct().getId())
                {
                    cnt += items[j].getQuantity();
                }
            }
            if (cnt >= X)
                return true;
        }
        return false;
    }

    double calculateDiscount(Order &order) override
    {
        if (!isApplicable(order))
            return 0.0;

        int X = deal.getbuyX();
        int Y = deal.getfreeY();

        const vector<OrderItem> &items = order.getItems();
        vector<pair<Product, int>> SanPham_SoLuong;

        for (size_t i = 0; i < items.size(); i++)
        {
            bool found = false;
            for (size_t j = 0; j < SanPham_SoLuong.size(); j++)
            {
                if (items[i].getProduct().getId() == SanPham_SoLuong[j].first.getId())
                {
                    SanPham_SoLuong[j].second += items[i].getQuantity();
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                SanPham_SoLuong.push_back(make_pair(items[i].getProduct(), items[i].getQuantity()));
            }
        }

        double totalDiscount = 0.0;
        for (size_t i = 0; i < SanPham_SoLuong.size(); i++)
        {
            int quantity = SanPham_SoLuong[i].second;
            double price = SanPham_SoLuong[i].first.getBasePrice();

            if (quantity >= X)
            {
                int giftQuantity = (quantity / X) * Y;
                if (giftQuantity > quantity)
                    giftQuantity = quantity;

                double dealPercent = (deal.getdiscountPercent() > 1.0)
                                         ? (deal.getdiscountPercent() / 100.0)
                                         : deal.getdiscountPercent();
                totalDiscount += (giftQuantity * price) + (quantity * price * dealPercent);
            }
        }
        return totalDiscount;
    }
};