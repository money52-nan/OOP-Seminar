#pragma once

#include"Customer"
#include"OrderItem"

class Order{
protected:
string OrderID;
Customer customer;
vector<OrderItem> Items;

vector<Voucher> AppliedVoucher;
MemberCoupon AppliedMemberCoupon;
BirthdayCoupon AppliedBirthdayCoupon;

public:
double calculateOriginalTotal(){
double dem=0;
  for(int i =0; i < Items.size(); i++){
  dem+=Items[i];
  }
  return dem;
}
double calculateTotalDiscount(){
  int max = AppliedVoucher[0];
  for(int i =0; i<AppliedVoucher.size() ; i++){
  if( max < AppliedVoucher[i]){
    max = AppliedVoucher[i];
  } 
  }
  return AppliedMemberCoupon + AppliedBirthdayCoupon + max;
}
double calculateFinalTotal(){
  return calculateOriginalTotal() - calculateTotalDiscount();
}

}
