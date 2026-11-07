// #pragma once
// #include <string>

// // Kiểu liệt kê các hạng thành viên
// enum class MemberTier {
//     BRONZE,
//     SILVER,
//     GOLD,
//     DIAMOND
// };

// // Kiểu liệt kê các sự kiện khuyến mãi toàn sàn
// enum class EventType {
//     DOUBLE_DAY_1_1_TO_12_12,
//     APP_BIRTHDAY,
//     TET_HOLIDAY
// };

// class Product {
// public:
//     std::string productId;
//     std::string name;
//     double basePrice; // Giá gốc của sản phẩm

//     Product(std::string id, std::string n, double price)
//         : productId(id), name(n), basePrice(price) {}
// };

// class MemberCoupon {
// public:
//     std::string code;
//     MemberTier requiredTier;
//     double discountPercent;

//     MemberCoupon(std::string c, MemberTier tier, double percent)
//         : code(c), requiredTier(tier), discountPercent(percent) {}
// };

// class BirthdayCoupon {
// public:
//     std::string code;
//     double discountPercent;
//     double maxCap; // Số tiền giảm tối đa

//     BirthdayCoupon(std::string c, double percent, double cap)
//         : code(c), discountPercent(percent), maxCap(cap) {}
// };

// class ProductDeal {
// public:
//     std::string dealId;
//     int buyX;
//     int freeY;
//     double discountPercent;

//     ProductDeal(std::string id, int x, int y, double percent)
//         : dealId(id), buyX(x), freeY(y), discountPercent(percent) {}
// };
#pragma once
#include <string>

enum class MemberTier
{
    BRONZE = 1,
    SILVER = 2,
    GOLD = 3,
    DIAMOND = 4
};

enum class EventType
{
    DOUBLE_DAY_1_1_TO_12_12,
    APP_BIRTHDAY,
    TET_HOLIDAY
};

class Product
{
public:
    std::string productId;
    std::string name;
    double basePrice;

    Product(std::string id = "", std::string n = "", double price = 0.0)
        : productId(id), name(n), basePrice(price) {}

    // Hỗ trợ cả OrderItem.h lẫn ProductDealStrategy.h
    std::string getId() const { return productId; }
    double getBasePrice() const { return basePrice; }
    double getOriginalPrice() const { return basePrice; }
};

class MemberCoupon
{
public:
    std::string code;
    MemberTier requiredTier;
    double discountPercent; // Quy ước: 0.1 = 10%, hoặc tự động chuẩn hóa trong hàm getter

    MemberCoupon(std::string c = "", MemberTier tier = MemberTier::BRONZE, double percent = 0.0)
        : code(c), requiredTier(tier), discountPercent(percent) {}

    MemberTier get_RequireTier() const { return requiredTier; }
    double get_DiscountPercent() const
    {
        return (discountPercent > 1.0) ? (discountPercent / 100.0) : discountPercent;
    }
};

class BirthdayCoupon
{
public:
    std::string code;
    double discountPercent;
    double maxCap;

    BirthdayCoupon(std::string c = "", double percent = 0.0, double cap = 0.0)
        : code(c), discountPercent(percent), maxCap(cap) {}

    double get_DiscounPercent() const
    {
        return (discountPercent > 1.0) ? (discountPercent / 100.0) : discountPercent;
    }
    double getMaxCap() const { return maxCap; }
};

class ProductDeal
{
public:
    std::string dealId;
    int buyX;
    int freeY;
    double discountPercent;

    ProductDeal(std::string id = "", int x = 1, int y = 0, double percent = 0.0)
        : dealId(id), buyX(x), freeY(y), discountPercent(percent) {}

    int getbuyX() const { return buyX; }
    int getfreeY() const { return freeY; }
    double getdiscountPercent() const { return discountPercent; }
};