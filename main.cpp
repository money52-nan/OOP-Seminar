#include "Console.h"
#include "DiscountConfig.h"

int main()
{
    // 1. Khởi tạo Khách hàng mặc định: "Mac Dinh", Hạng BRONZE, NS: 01/01/<năm hiện tại>
    string defaultDob = "01/01/" + to_string(getCurrentYear());
    Customer defaultCustomer("Mac Dinh", defaultDob, MemberTier::BRONZE);

    // 2. Khởi tạo dữ liệu khuyến mãi (Coupons, Deals & Vouchers)
    MemberCoupon goldCoupon("VIP-GOLD", MemberTier::GOLD, 0.05);   // Giảm 5% hạng GOLD+
    DiscountConfig config = loadDiscountConfig();

    BirthdayCoupon bdayCoupon(
        "HPBD",
        config.birthdayPercent / 100.0,
        config.birthdayMaxCap
    );
    ProductDeal deal2Tang1("DEAL-2T1", 2, 1, 0.0);                 // Mua 2 tặng 1 cùng mã SP
    FixedVoucher vchFixed("VCH-80K", 1000000, 100000);             // Đơn >= 1tr giảm 80k
    CappedPercentVoucher vchCap("VCH-10P", 1500000, 0.10, 120000); // Đơn >= 1.5tr giảm 10% (trần 120k)

    // 3. Khởi tạo 5 Concrete Strategies
    MembershipStrategy memberStrat(goldCoupon);
    BirthdayStrategy bdayStrat(bdayCoupon);
    EventCampaignStrategy eventStrat;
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