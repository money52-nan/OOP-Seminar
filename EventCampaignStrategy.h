#include "Models.h"
#include "DiscountStrategy.h"
#include "DiscountConfig.h"
#include "Order.h"
#include "OrderItem.h"

#pragma once

class EventCampaignStrategy : public DiscountStrategy {
private:
    EventType SuKien;
    DiscountConfig config;

public:
    EventCampaignStrategy(const DiscountConfig& c) : config(c) {}

    bool isApplicable(Order& order) override;
    double calculateDiscount(Order& order) override;
};

bool EventCampaignStrategy::isApplicable(Order &order)
{
    time_t now = time(nullptr);
    tm *today = localtime(&now);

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

double EventCampaignStrategy::calculateDiscount(Order& order) {
    if (!isApplicable(order))
        return 0.0;

    double discountPercent = 0;

    switch (SuKien) {
        case EventType::DOUBLE_DAY_1_1_TO_12_12:
            discountPercent = config.get("EVENT_DOUBLE_DAY");
            break;

        case EventType::APP_BIRTHDAY:
            discountPercent = config.get("EVENT_APP_BIRTHDAY");
            break;

        case EventType::TET_HOLIDAY:
            discountPercent = config.get("EVENT_TET");
            break;
    }

    double total = order.calculateOriginalTotal();

    return total * discountPercent / 100.0;
}