#pragma once

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <cctype>
#include <cstdlib>

#include "Models.h"
#include "Customer.h"
#include "OrderItem.h"
#include "Voucher.h"
#include "FixedVoucher.h"
#include "CappedPercentVoucher.h"
#include "DiscountStrategy.h"
#include "Order.h"
#include "MembershipStrategy.h"
#include "BirthdayStrategy.h"
#include "EventCampaignStrategy.h"
#include "ProductDealStrategy.h"
#include "VoucherStrategy.h"

using namespace std;

inline void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[1;1H";
#endif
}

inline int getCurrentYear()
{
    time_t now = time(nullptr);
    return localtime(&now)->tm_year + 1900;
}

inline int getCurrentMonth()
{
    time_t now = time(nullptr);
    return localtime(&now)->tm_mon + 1;
}

inline string trimAndCleanSpaces(const string &str)
{
    stringstream ss(str);
    string word, result = "";
    while (ss >> word)
    {
        if (!result.empty())
            result += " ";
        result += word;
    }
    return result;
}

inline string formatProperName(const string &str)
{
    string cleaned = trimAndCleanSpaces(str);
    bool newWord = true;
    for (char &c : cleaned)
    {
        if (isspace(static_cast<unsigned char>(c)))
        {
            newWord = true;
        }
        else if (newWord)
        {
            c = toupper(static_cast<unsigned char>(c));
            newWord = false;
        }
        else
        {
            c = tolower(static_cast<unsigned char>(c));
        }
    }
    return cleaned;
}

inline string formatVND(double amount)
{
    long long val = static_cast<long long>(amount + 0.5);
    bool isNegative = (val < 0);
    if (isNegative)
        val = -val;

    string s = to_string(val);
    int insertPos = static_cast<int>(s.length()) - 3;
    while (insertPos > 0)
    {
        s.insert(insertPos, ",");
        insertPos -= 3;
    }
    return (isNegative ? "-" : "") + s + " VND";
}

inline string getTierString(MemberTier tier)
{
    switch (tier)
    {
    case MemberTier::DIAMOND:
        return "DIAMOND";
    case MemberTier::GOLD:
        return "GOLD";
    case MemberTier::SILVER:
        return "SILVER";
    default:
        return "BRONZE";
    }
}

// KIỂM TRA ĐẦU VÀO

inline bool isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

inline int getDaysInMonth(int month, int year)
{
    switch (month)
    {
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        return 31;
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    case 2:
        return isLeapYear(year) ? 29 : 28;
    default:
        return 0;
    }
}

inline int inputIntInRange(const string &prompt, int minVal, int maxVal)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
        {
            cin.clear();
            continue;
        }
        line = trimAndCleanSpaces(line);
        if (line.empty())
        {
            cout << "  [LOI] Khong duoc de trong! Vui long nhap so tu " << minVal << " den " << maxVal << ".\n";
            continue;
        }
        bool allDigits = true;
        for (char c : line)
        {
            if (!isdigit(static_cast<unsigned char>(c)))
            {
                allDigits = false;
                break;
            }
        }
        if (!allDigits)
        {
            cout << "  [LOI] '" << line << "' khong hop le! Vui long chi nhap so nguyen.\n";
            continue;
        }
        try
        {
            int val = stoi(line);
            if (val < minVal || val > maxVal)
            {
                cout << "  [LOI] Vui long nhap so trong khoang [" << minVal << " - " << maxVal << "]!\n";
                continue;
            }
            return val;
        }
        catch (...)
        {
            cout << "  [LOI] So nhap vao qua lon! Vui long nhap lai.\n";
        }
    }
}

inline double inputPositiveDouble(const string &prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
        {
            cin.clear();
            continue;
        }
        line = trimAndCleanSpaces(line);
        if (line.empty())
        {
            cout << "  [LOI] Khong duoc de trong!\n";
            continue;
        }

        int dotCount = 0;
        bool validChars = true;
        for (char c : line)
        {
            if (c == '.')
                dotCount++;
            else if (!isdigit(static_cast<unsigned char>(c)))
            {
                validChars = false;
                break;
            }
        }
        if (!validChars || dotCount > 1 || line == ".")
        {
            cout << "  [LOI] '" << line << "' khong phai so tien hop le!\n";
            continue;
        }
        try
        {
            double val = stod(line);
            if (val <= 0)
            {
                cout << "  [LOI] Don gia phai lon hon 0!\n";
                continue;
            }
            return val;
        }
        catch (...)
        {
            cout << "  [LOI] Gia tri vuot gioi han!\n";
        }
    }
}

inline string inputValidCustomerName(const string &prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
        {
            cin.clear();
            continue;
        }
        line = trimAndCleanSpaces(line);
        if (line.length() < 2)
        {
            cout << "  [LOI] Ten phai co it nhat 2 ky tu!\n";
            continue;
        }
        bool isValid = true;
        for (char c : line)
        {
            if (!isalpha(static_cast<unsigned char>(c)) && !isspace(static_cast<unsigned char>(c)))
            {
                isValid = false;
                break;
            }
        }
        if (!isValid)
        {
            cout << "  [LOI] Ten '" << line << "' khong hop le (khong duoc chua so hoac ky tu dac biet)!\n";
            continue;
        }
        return formatProperName(line);
    }
}

inline string inputValidDateOfBirth(const string &prompt)
{
    int currentYear = getCurrentYear();
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
        {
            cin.clear();
            continue;
        }
        line = trimAndCleanSpaces(line);

        int slashCount = 0;
        bool validChars = true;
        for (char c : line)
        {
            if (c == '/')
                slashCount++;
            else if (!isdigit(static_cast<unsigned char>(c)))
            {
                validChars = false;
                break;
            }
        }
        if (!validChars || slashCount != 2)
        {
            cout << "  [LOI] Sai dinh dang! Hay nhap dung dd/mm/yyyy (VD: 19/01/2006).\n";
            continue;
        }

        stringstream ss(line);
        string sDay, sMonth, sYear;
        getline(ss, sDay, '/');
        getline(ss, sMonth, '/');
        getline(ss, sYear);

        if (sDay.empty() || sMonth.empty() || sYear.length() != 4)
        {
            cout << "  [LOI] Nam sinh phai du 4 chu so theo dang dd/mm/yyyy!\n";
            continue;
        }
        try
        {
            int day = stoi(sDay), month = stoi(sMonth), year = stoi(sYear);
            if (year < 1900 || year > currentYear)
            {
                cout << "  [LOI] Nam sinh (" << year << ") phai tu 1900 den " << currentYear << "!\n";
                continue;
            }
            if (month < 1 || month > 12)
            {
                cout << "  [LOI] Thang sinh (" << month << ") phai tu 01 den 12!\n";
                continue;
            }
            int maxDay = getDaysInMonth(month, year);
            if (day < 1 || day > maxDay)
            {
                cout << "  [LOI] Thang " << month << "/" << year << " chi co toi da " << maxDay << " ngay!\n";
                continue;
            }
            ostringstream formatted;
            formatted << setfill('0') << setw(2) << day << "/"
                      << setfill('0') << setw(2) << month << "/"
                      << setw(4) << year;
            return formatted.str();
        }
        catch (...)
        {
            cout << "  [LOI] Ngay sinh khong hop le!\n";
        }
    }
}

inline string inputValidProductId(const string &prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
        {
            cin.clear();
            continue;
        }
        line = trimAndCleanSpaces(line);
        if (line.empty())
        {
            cout << "  [LOI] Ma SP khong duoc de trong!\n";
            continue;
        }
        bool valid = true;
        for (char &c : line)
        {
            if (!isalnum(static_cast<unsigned char>(c)))
            {
                valid = false;
                break;
            }
            c = toupper(static_cast<unsigned char>(c));
        }
        if (!valid)
        {
            cout << "  [LOI] Ma SP chi duoc chua chu cai va so (VD: P05)!\n";
            continue;
        }
        return line;
    }
}

inline string inputValidProductName(const string &prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
        {
            cin.clear();
            continue;
        }
        line = trimAndCleanSpaces(line);
        if (line.length() < 2)
        {
            cout << "  [LOI] Ten SP qua ngan!\n";
            continue;
        }
        bool hasLetter = false;
        for (char c : line)
        {
            if (isalpha(static_cast<unsigned char>(c)))
            {
                hasLetter = true;
                break;
            }
        }
        if (!hasLetter)
        {
            cout << "  [LOI] Ten SP phai chua chu cai (khong duoc toan so)!\n";
            continue;
        }
        return line;
    }
}

// QUẢN LÝ FILE DATABASE (products_db.txt & customers_db.txt)

const string PRODUCT_DB_FILE = "products_db.txt";
const string CUSTOMER_DB_FILE = "customers_db.txt";

inline void loadOrInitProductDB(vector<Product> &catalog)
{
    catalog.clear();
    ifstream inFile(PRODUCT_DB_FILE);
    if (inFile.is_open())
    {
        string line;
        while (getline(inFile, line))
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string id, name, priceStr;
            if (getline(ss, id, '|') && getline(ss, name, '|') && getline(ss, priceStr, '|'))
            {
                try
                {
                    catalog.push_back(Product(id, name, stod(priceStr)));
                }
                catch (...)
                {
                }
            }
        }
        inFile.close();
    }

    if (catalog.empty())
    {
        catalog = {
            Product("P01", "Ao len", 200000),
            Product("P02", "Sweater", 300000),
            Product("P03", "Do ngu Noel cho be", 100000),
            Product("P04", "Cay thong Noel", 500000),
            Product("P05", "Tui qua may man", 20000)};
        ofstream outFile(PRODUCT_DB_FILE);
        for (const auto &p : catalog)
        {
            outFile << p.getId() << "|" << p.name << "|" << fixed << setprecision(0) << p.getBasePrice() << "\n";
        }
        outFile.close();
    }
}

inline void saveProductToDB(const Product &p)
{
    ofstream outFile(PRODUCT_DB_FILE, ios::app);
    if (outFile.is_open())
    {
        outFile << p.getId() << "|" << p.name << "|" << fixed << setprecision(0) << p.getBasePrice() << "\n";
        outFile.close();
    }
}

inline void loadOrInitCustomerDB(vector<Customer> &customers)
{
    customers.clear();
    string curMonthStr = (getCurrentMonth() < 10 ? "0" : "") + to_string(getCurrentMonth());
    ifstream inFile(CUSTOMER_DB_FILE);
    if (inFile.is_open())
    {
        string line;
        while (getline(inFile, line))
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string name, dob, tierStr;
            if (getline(ss, name, '|') && getline(ss, dob, '|') && getline(ss, tierStr, '|'))
            {
                try
                {
                    int t = stoi(tierStr);
                    customers.push_back(Customer(name, dob, static_cast<MemberTier>(t)));
                }
                catch (...)
                {
                }
            }
        }
        inFile.close();
    }

    if (customers.empty())
    {
        customers = {
            Customer("Mac Dinh", "01/01/" + to_string(getCurrentYear()), MemberTier::BRONZE),
            Customer("Dang Minh Tien", "15/05/2007", MemberTier::BRONZE),
            Customer("Vuong Xuan Trong", "19/05/2007", MemberTier::SILVER),
            Customer("Dinh Bao Thy", "24/12/2007", MemberTier::DIAMOND),
            Customer("Nguyen Hoang Mong Thy", "29/08/2007", MemberTier::DIAMOND),
            Customer("To Hoang Thong", "17/10/2007", MemberTier::GOLD),

        };
        ofstream outFile(CUSTOMER_DB_FILE);
        for (const auto &c : customers)
        {
            outFile << c.getName() << "|" << c.getDatebirth() << "|" << static_cast<int>(c.getTier()) << "\n";
        }
        outFile.close();
    }
}

inline void saveCustomerToDB(const Customer &c)
{
    ofstream outFile(CUSTOMER_DB_FILE, ios::app);
    if (outFile.is_open())
    {
        outFile << c.getName() << "|" << c.getDatebirth() << "|" << static_cast<int>(c.getTier()) << "\n";
        outFile.close();
    }
}

inline void addOrMergeCartItem(vector<OrderItem> &cart, const Product &prod, int qty)
{
    for (size_t i = 0; i < cart.size(); ++i)
    {
        if (cart[i].getProduct().getId() == prod.getId())
        {
            int newQty = cart[i].getQuantity() + qty;
            cart[i] = OrderItem(prod, newQty);
            return;
        }
    }
    cart.push_back(OrderItem(prod, qty));
}

// BỘ ĐIỀU KHIỂN GIAO DIỆN TƯƠNG TÁC

struct StratEntry
{
    string name;
    DiscountStrategy *ptr;
    string failReason;
};
const int FRAME_W = 80;

inline void printLine(char c = '=')
{
    cout << string(FRAME_W, c) << "\n";
}

inline void printCenter(const string &text)
{
    int pad = (FRAME_W - static_cast<int>(text.length())) / 2;
    if (pad < 0)
        pad = 0;
    cout << string(pad, ' ') << text << "\n";
}

inline string fitText(const string &s, size_t maxLen)
{
    if (s.length() <= maxLen)
        return s;
    return (maxLen > 3) ? s.substr(0, maxLen - 3) + "..." : s.substr(0, maxLen);
}

inline void printWrapped(const string &prefix, const string &text)
{
    size_t indent = prefix.length();
    size_t maxContent = (FRAME_W > static_cast<int>(indent)) ? (FRAME_W - indent) : 20;

    stringstream ss(text);
    string word, line;
    bool firstLine = true;

    while (ss >> word)
    {
        if (!line.empty() && line.length() + 1 + word.length() > maxContent)
        {
            cout << (firstLine ? prefix : string(indent, ' ')) << line << "\n";
            firstLine = false;
            line = word;
        }
        else
        {
            if (!line.empty())
                line += " ";
            line += word;
        }
    }
    if (!line.empty() || firstLine)
    {
        cout << (firstLine ? prefix : string(indent, ' ')) << line << "\n";
    }
}

inline void runInteractiveDashboard(
    Customer &customer,
    DiscountStrategy *memberStrat,
    DiscountStrategy *bdayStrat,
    DiscountStrategy *eventStrat,
    DiscountStrategy *dealStrat,
    DiscountStrategy *voucherStrat)
{
    vector<Product> productCatalog;
    vector<Customer> customerDB;
    loadOrInitProductDB(productCatalog);
    loadOrInitCustomerDB(customerDB);

    string defaultDob = "01/01/" + to_string(getCurrentYear());
    vector<OrderItem> cartItems; // Giỏ hàng ban đầu trống

    int strategyMode = 0;
    string statusMessage = "Gio hang dang trong. Hay chon [1] de chon mua san pham tu Kho!";

    while (true)
    {
        clearScreen();

        Order currentOrder("ORD-2026", customer);
        for (const auto &item : cartItems)
        {
            currentOrder.addItem(item);
        }

        bool hasItems = !cartItems.empty();

        vector<StratEntry> allStrats = {
            {"1. MembershipStrategy", memberStrat, "Yeu cau Hang GOLD/DIAMOND"},
            {"2. BirthdayStrategy", bdayStrat, "Chua dung thang sinh nhat"},
            {"3. EventCampaignStrategy", eventStrat, "Hom nay khong phai ngay su kien"},
            {"4. ProductDealStrategy", dealStrat, "Chua du so luong san pham"},
            {"5. VoucherStrategy", voucherStrat, "Don hang chua dat dieu kien"}};

        int bestIdx = -1;
        double bestSaving = 0.0;
        if (hasItems)
        {
            for (int i = 0; i < 5; ++i)
            {
                if (allStrats[i].ptr->isApplicable(currentOrder))
                {
                    double d = allStrats[i].ptr->calculateDiscount(currentOrder);
                    if (d > bestSaving)
                    {
                        bestSaving = d;
                        bestIdx = i;
                    }
                }
            }
        }

        vector<bool> injected(5, false);
        if (hasItems)
        {
            if (strategyMode == 0)
            {
                for (int i = 0; i < 5; ++i)
                {
                    currentOrder.addStrategy(allStrats[i].ptr);
                    injected[i] = true;
                }
            }
            else if (strategyMode == 1)
            {
                if (bestIdx != -1)
                {
                    currentOrder.addStrategy(allStrats[bestIdx].ptr);
                    injected[bestIdx] = true;
                }
            }
            else if (strategyMode >= 2 && strategyMode <= 6)
            {
                int idx = strategyMode - 2;
                currentOrder.addStrategy(allStrats[idx].ptr);
                injected[idx] = true;
            }
        }

        // ==================== GIAO DIEN CHINH (KHUNG 80 KY TU) ====================
        printLine('=');
        printCenter("HE THONG DINH GIA KHUYEN MAI (STRATEGY PATTERN)");
        printLine('=');

        cout << "  Khach hang : " << left << setw(22) << fitText(customer.getName(), 22)
             << " | Hang: " << left << setw(7) << getTierString(customer.getTier())
             << " | NS: " << customer.getDatebirth()
             << (customer.BirthdayMonth() ? " [SN!]" : "") << "\n";
        printLine('-');

        cout << "  GIO HANG:\n";
        if (!hasItems)
        {
            cout << "    (Gio hang dang trong - Bam phim [1] de them san pham)\n";
        }
        else
        {
            for (const auto &item : cartItems)
            {
                string idTag = "[" + fitText(item.getProduct().getId(), 5) + "]";
                cout << "  - " << left << setw(7) << idTag << " "
                     << left << setw(24) << fitText(item.getProduct().name, 24)
                     << " | SL: " << right << setw(4) << item.getQuantity()
                     << " | Don gia: " << right << setw(16) << formatVND(item.getProduct().getBasePrice())
                     << "\n";
            }
        }
        printLine('-');

        string modeName = (strategyMode == 0)   ? "TU DONG CONG DON TAT CA"
                          : (strategyMode == 1) ? "TU DONG CHON 1 UU DAI TOT NHAT"
                                                : "CHI AP DUNG RIENG [" + allStrats[strategyMode - 2].name + "]";
        printWrapped("  CHE DO STRATEGY : ", modeName);
        cout << "  CAC PHUONG THUC UU DAI:\n";

        for (int i = 0; i < 5; ++i)
        {
            bool eligible = hasItems && allStrats[i].ptr->isApplicable(currentOrder);
            double disc = eligible ? allStrats[i].ptr->calculateDiscount(currentOrder) : 0.0;

            cout << "  " << left << setw(25) << fitText(allStrats[i].name, 25) << ": ";
            if (!hasItems)
            {
                cout << left << setw(13) << "[CHO GIO]" << " (Gio hang dang trong)\n";
            }
            else if (!eligible)
            {
                string reason = "(" + allStrats[i].failReason + ")";
                cout << left << setw(13) << "[CHUA DU DK]" << " " << fitText(reason, 37) << "\n";
            }
            else if (injected[i])
            {
                cout << left << setw(13) << "[AP DUNG]" << " Giam: "
                     << right << setw(17) << ("-" + formatVND(disc)) << "\n";
            }
            else
            {
                cout << left << setw(13) << "[BO QUA]" << " Du DK: "
                     << right << setw(16) << ("-" + formatVND(disc)) << "\n";
            }
        }
        printLine('-');

        cout << "  => TONG TIEN GOC       : " << right << setw(17) << formatVND(currentOrder.calculateOriginalTotal()) << "\n";
        cout << "  => TONG TIEN DUOC GIAM : " << right << setw(17) << ("-" + formatVND(currentOrder.calculateTotalDiscount())) << "\n";
        cout << "  => THANH TIEN          : " << right << setw(17) << formatVND(currentOrder.calculateFinalTotal()) << "\n";
        printLine('-');

        cout << "  MENU:\n";
        cout << "    [1] Mua san pham (Hoac them SP moi vao Kho)\n";
        cout << "    [2] Xoa sach gio hang\n";
        cout << "    [3] Thong tin Khach hang\n";
        cout << "    [4] Doi chien luoc khuyen mai\n";
        cout << "    [5] Reset toan bo ve trang thai mac dinh ban dau\n";
        cout << "    [0] Thoat chuong trinh\n";
        printLine('=');

        printWrapped("  [THONG BAO]: ", statusMessage);
        printLine('=');
        cout << left;
        // ==========================================================================

        int choice = inputIntInRange(" >> Chon thao tac (0-5): ", 0, 5);

        if (choice == 0)
        {
            cout << "\nCam on ban da su dung he thong!\n";
            break;
        }
        else if (choice == 1)
        {
            cout << "\n";
            printLine('-');
            cout << "  KHO SAN PHAM:\n";
            for (size_t i = 0; i < productCatalog.size(); ++i)
            {
                string idTag = "[" + fitText(productCatalog[i].getId(), 5) + "]";
                cout << "  " << right << setw(2) << (i + 1) << ". "
                     << left << setw(7) << idTag << " "
                     << left << setw(26) << fitText(productCatalog[i].name, 26)
                     << " | Gia: " << right << setw(15) << formatVND(productCatalog[i].getBasePrice()) << "\n";
            }
            int addNewOption = static_cast<int>(productCatalog.size()) + 1;
            cout << "  " << right << setw(2) << addNewOption << ". [+] Them san pham moi vao Kho & Mua ngay\n";
            cout << "  " << right << setw(2) << 0 << ". Quay lai\n"
                 << left;
            printLine('-');

            int pChoice = inputIntInRange("  >> Chon san pham (0-" + to_string(addNewOption) + "): ", 0, addNewOption);
            if (pChoice >= 1 && pChoice <= static_cast<int>(productCatalog.size()))
            {
                Product selectedProd = productCatalog[pChoice - 1];
                int qty = inputIntInRange("  + Nhap so luong mua (1-10000): ", 1, 10000);
                addOrMergeCartItem(cartItems, selectedProd, qty);
                statusMessage = "Da them " + to_string(qty) + " [" + selectedProd.name + "] vao gio hang!";
            }
            else if (pChoice == addNewOption)
            {
                string id = inputValidProductId("  + Nhap ma SP moi (VD: P06): ");
                bool exists = false;
                for (const auto &p : productCatalog)
                {
                    if (p.getId() == id)
                    {
                        exists = true;
                        break;
                    }
                }
                if (exists)
                {
                    statusMessage = "Loi: Ma SP [" + id + "] da ton tai trong Kho! Hay chon tu danh sach.";
                }
                else
                {
                    string name = inputValidProductName("  + Nhap ten SP moi: ");
                    double price = inputPositiveDouble("  + Nhap don gia goc (VND): ");
                    int qty = inputIntInRange("  + Nhap so luong mua (1-10000): ", 1, 10000);

                    Product newProd(id, name, price);
                    productCatalog.push_back(newProd);
                    saveProductToDB(newProd);
                    addOrMergeCartItem(cartItems, newProd, qty);
                    statusMessage = "Da luu [" + id + "] vao kho va them x" + to_string(qty) + " vao gio!";
                }
            }
        }
        else if (choice == 2)
        {
            if (cartItems.empty())
            {
                statusMessage = "Gio hang hien dang trong!";
            }
            else
            {
                cartItems.clear();
                statusMessage = "Da xoa sach gio hang!";
            }
        }
        else if (choice == 3)
        {
            cout << "\n";
            printLine('-');
            cout << "  DANH SACH KHACH HANG:\n";
            for (size_t i = 0; i < customerDB.size(); ++i)
            {
                cout << "  " << right << setw(2) << (i + 1) << ". "
                     << left << setw(24) << fitText(customerDB[i].getName(), 24)
                     << " | Hang: " << left << setw(7) << getTierString(customerDB[i].getTier())
                     << " | NS: " << customerDB[i].getDatebirth() << "\n";
            }
            int newCustOpt = static_cast<int>(customerDB.size()) + 1;
            cout << "  " << right << setw(2) << newCustOpt << ". [+] Nhap Khach hang moi & Luu vao kho\n";
            cout << "  " << right << setw(2) << 0 << ". Quay lai\n"
                 << left;
            printLine('-');

            int cChoice = inputIntInRange("  >> Chon khach hang (0-" + to_string(newCustOpt) + "): ", 0, newCustOpt);
            if (cChoice >= 1 && cChoice <= static_cast<int>(customerDB.size()))
            {
                customer = customerDB[cChoice - 1];
                statusMessage = "Da chuyen sang khach hang: " + customer.getName() + " (Hang " + getTierString(customer.getTier()) + ").";
            }
            else if (cChoice == newCustOpt)
            {
                string name = inputValidCustomerName("  + Nhap ho ten khach hang: ");
                string dob = inputValidDateOfBirth("  + Nhap ngay sinh (dd/mm/yyyy, VD: 19/01/2006): ");
                int tierInt = inputIntInRange("  + Chon hang (1:BRONZE, 2:SILVER, 3:GOLD, 4:DIAMOND): ", 1, 4);

                Customer newCust(name, dob, static_cast<MemberTier>(tierInt));
                customerDB.push_back(newCust);
                saveCustomerToDB(newCust);
                customer = newCust;
                statusMessage = "Da luu khach hang [" + name + "] vao Database va ap dung!";
            }
        }
        else if (choice == 4)
        {
            cout << "\n";
            printLine('-');
            cout << "  CHON CHE DO CHIEN LUOC KHUYEN MAI:\n";
            cout << "    0. Tu dong cong don tat ca uu dai du dieu kien\n";
            cout << "    1. Tu dong chon 1 uu dai duy nhat giam nhieu tien nhat\n";
            cout << "    2. Chi ap dung MembershipStrategy\n";
            cout << "    3. Chi ap dung BirthdayStrategy\n";
            cout << "    4. Chi ap dung EventCampaignStrategy\n";
            cout << "    5. Chi ap dung ProductDealStrategy\n";
            cout << "    6. Chi ap dung VoucherStrategy\n";
            printLine('-');

            strategyMode = inputIntInRange("  >> Chon che do (0-6): ", 0, 6);
            statusMessage = "Da hoan doi Che do Chien luoc Khuyen mai ngay tai Runtime!";
        }
        else if (choice == 5)
        {
            customer = Customer("Mac Dinh", defaultDob, MemberTier::BRONZE);
            cartItems.clear();
            strategyMode = 0;
            statusMessage = "Da Reset ve trang thai Mac Dinh (Hang BRONZE, Gio hang trong)!";
        }
    }
}