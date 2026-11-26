#pragma once
#include <fstream>
#include <string>
using namespace std;

struct DiscountConfig {
    double birthdayPercent = 20;
    double birthdayMaxCap = 150000;
};

/*đọc file và trả về các mức giảm giá
  Nếu không tìm thấy file, chương trình dùng giá trị mặc định*/
inline DiscountConfig loadDiscountConfig() {
    DiscountConfig config;

    ifstream file("discount_config.txt");

    string key;
    double value;
    char equalSign;

    while (getline(file, key, '=')) {
        if (!(file >> value))
            break;

        file.ignore(1000, '\n');

        if (key == "BIRTHDAY_DISCOUNT") {
            if (value >= 0 && value <= 100)
                config.birthdayPercent = value;
        }
        else if (key == "BIRTHDAY_MAX_CAP") {
            if (value >= 0)
                config.birthdayMaxCap = value;
        }
    }

    return config;
}