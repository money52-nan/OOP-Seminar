#include "Models.h"
#include "DiscountStrategy.h"
#include "Order.h"
#include "OrderItem.h"

#pragma once

class EventCampaignStrategy : public DiscountStrategy
{
    private:
        EventType SuKien; // Nên thêm cái này dô, tại vì mỗi sự kiện thì sẽ có mức giảm giá khác nhau
    public:
        bool isApplicable(Order& order) override;
        double calculateDiscount(Order& order) override;
};

bool EventCampaignStrategy::isApplicable(Order& order)
{
    time_t now = time(nullptr);
    tm* today = localtime(&now);

    if (today == nullptr)
        return false;

    int day = today->tm_mday;
    int month = today->tm_mon + 1;

    if (day == month)
    {
        SuKien = EventType::DOUBLE_DAY_1_1_TO_12_12;
        return true;
    }

    if (day == 10 && month == 8)
    {
        SuKien = EventType::APP_BIRTHDAY;
        return true;
    }

    if (day == 6 && month == 2)
    {
        SuKien = EventType::TET_HOLIDAY;
        return true;
    }

    return false;
}

double EventCampaignStrategy::calculateDiscount(Order& order)
{
    if(!isApplicable(order))
    {
        return 0.0; // Không phải là đơn được giảm giá thì số tiền được giảm là 0 đồng
    }

    int discountPercent = 0; // Phần trăm được giảm giá

    switch(SuKien) // Mỗi sự kiện có mức giảm giá khác nhau
    {
        case EventType::DOUBLE_DAY_1_1_TO_12_12:
            discountPercent = 10;
            break;
        case EventType::APP_BIRTHDAY:
            discountPercent = 30;
            break;
        case EventType::TET_HOLIDAY:
            discountPercent = 20;
            break;
        default:
            break;
    }

    double total = order.calculateOriginalTotal(); // Tính tổng giá ban đầu của đơn hàng
    return (total * discountPercent / 100.0); // Công thức tính số tiền được giảm cho toàn đơn
}