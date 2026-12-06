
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