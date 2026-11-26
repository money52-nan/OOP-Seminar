#pragma once
#include <fstream>
#include <string>
#include <map>
#include <stdexcept>
using namespace std;

class DiscountConfig {
private:
    map<string, double> values;

public:
    // Đọc dữ liệu từ file
    void load(const string& filename) {
        ifstream file(filename);

        if (!file.is_open()) {
            throw runtime_error("Khong mo duoc file cau hinh!");
        }

        string line;

        while (getline(file, line)) {
            if (line.empty())
                continue;

            size_t pos = line.find('=');

            if (pos == string::npos)
                continue;

            string key = line.substr(0, pos);
            double value = stod(line.substr(pos + 1));

            values[key] = value;
        }

        file.close();
    }

    // Lấy giá trị của thông số khuyến mãi dựa vào tên của nó
    double get(const string& key) const {
        return values.at(key);
    }
};