#include "Console.h"
#include "DiscountConfig.h"

int main()
{
    // 1. Khởi tạo Khách hàng mặc định: "Mac Dinh", Hạng BRONZE, NS: 01/01/<năm hiện tại>
    string defaultDob = "01/01/" + to_string(getCurrentYear());
    Customer defaultCustomer("Mac Dinh", defaultDob, MemberTier::BRONZE);

    // Đọc file cấu hình giảm giá
    DiscountConfig config;
    config.load("discount_config.txt");

    // 2. Khởi tạo dữ liệu khuyến mãi (Coupons, Deals & Vouchers)
    MemberCoupon goldCoupon(
        "VIP-GOLD",
        MemberTier::GOLD,
        config.get("MEMBER_DISCOUNT") / 100.0
    );

    BirthdayCoupon bdayCoupon(
        "HPBD",
        config.get("BIRTHDAY_DISCOUNT") / 100.0,
        config.get("BIRTHDAY_MAX_CAP")
    );

    ProductDeal deal2Tang1(
        "PRODUCT-DEAL",
        static_cast<int>(config.get("DEAL_BUY_X")),
        static_cast<int>(config.get("DEAL_FREE_Y")),
        config.get("DEAL_DISCOUNT") / 100.0
    );

    FixedVoucher vchFixed(
        "VCH-FIXED",
        config.get("VOUCHER_FIXED_MIN_ORDER"),
        config.get("VOUCHER_FIXED_AMOUNT")
    );

    CappedPercentVoucher vchCap(
        "VCH-PERCENT",
        config.get("VOUCHER_PERCENT_MIN_ORDER"),
        config.get("VOUCHER_PERCENT") / 100.0,
        config.get("VOUCHER_PERCENT_MAX_CAP")
    );

    // 3. Khởi tạo 5 Concrete Strategies
    MembershipStrategy memberStrat(goldCoupon);
    BirthdayStrategy bdayStrat(bdayCoupon);
    EventCampaignStrategy eventStrat(config);
    ProductDealStrategy dealStrat(deal2Tang1);

    VoucherStrategy voucherStrat;
    voucherStrat.addVoucher(&vchFixed);
    voucherStrat.addVoucher(&vchCap);

    // 4. Chạy hệ thống
    runInteractiveDashboard(
        defaultCustomer,
        &memberStrat,
        &bdayStrat,
        &eventStrat,
        &dealStrat,
        &voucherStrat);

    return 0;
}