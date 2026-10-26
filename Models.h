#pragma once
#include <string>

// Kiểu liệt kê các hạng thành viên
enum class MemberTier {
    BRONZE,   
    SILVER,   
    GOLD,     
    DIAMOND  
};

// Kiểu liệt kê các sự kiện khuyến mãi toàn sàn
enum class EventType {
    DOUBLE_DAY_1_1_TO_12_12, 
    APP_BIRTHDAY,            
    TET_HOLIDAY             
};

class Product {
public:
    std::string productId;
    std::string name;
    double basePrice; // Giá gốc của sản phẩm

    Product(std::string id, std::string n, double price) 
        : productId(id), name(n), basePrice(price) {}
};

class MemberCoupon {
public:
    std::string code;
    MemberTier requiredTier; 
    double discountPercent;

    MemberCoupon(std::string c, MemberTier tier, double percent)
        : code(c), requiredTier(tier), discountPercent(percent) {}
};

class BirthdayCoupon {
public:
    std::string code;
    double discountPercent;
    double maxCap; // Số tiền giảm tối đa 

    BirthdayCoupon(std::string c, double percent, double cap)
        : code(c), discountPercent(percent), maxCap(cap) {}
};

class ProductDeal {
public:
    std::string dealId;
    int buyX;                
    int freeY;              
    double discountPercent;  

    ProductDeal(std::string id, int x, int y, double percent)
        : dealId(id), buyX(x), freeY(y), discountPercent(percent) {}
};
