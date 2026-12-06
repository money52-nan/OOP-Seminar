
#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include "Models.h"
#include "Customer.h"
#include "OrderItem.h"
#include "Voucher.h"
#include "DiscountStrategy.h"

using namespace std;

class Order
{
protected:
  string OrderID;
  Customer customer;
  vector<OrderItem> Items;
  vector<DiscountStrategy *> Strategies; // Danh sách các chiến lược khuyến mãi

public:
  Order(string id, Customer cust) : OrderID(id), customer(cust) {}

  void addItem(const OrderItem &item) { Items.push_back(item); }
  void addStrategy(DiscountStrategy *strategy)
  {
    if (strategy != nullptr)
      Strategies.push_back(strategy);
  }

  Customer &get_Customer() { return customer; }
  const Customer &get_Customer() const { return customer; }
  vector<OrderItem> &getItems() { return Items; }
  const vector<OrderItem> &getItems() const { return Items; }

  double calculateOriginalTotal() const
  {
    double dem = 0.0;
    for (size_t i = 0; i < Items.size(); i++)
    {
      dem += Items[i].getSubTotal();
    }
    return dem;
  }

  double calculateTotalDiscount()
  {
    double totalDiscount = 0.0;
    for (size_t i = 0; i < Strategies.size(); i++)
    {
      if (Strategies[i]->isApplicable(*this))
      {
        totalDiscount += Strategies[i]->calculateDiscount(*this);
      }
    }
    return min(totalDiscount, calculateOriginalTotal());
  }
 
  double calculateFinalTotal()
  {
    return calculateOriginalTotal() - calculateTotalDiscount();
  }
};