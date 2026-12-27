#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include <ctime>

using namespace std;

// Kiểm tra số thực dương (> 0): dùng cho diện tích, giá tiền, phụ phí
inline bool isPositiveDouble(const string& str) {
    if (str.empty()) return false;
    stringstream ss(str);
    double val;
    char remain;
    if ((ss >> val) && !(ss >> remain)) {
        return val > 0.0;
    }
    return false;
}

// Kiểm tra số thực không âm (>= 0): dùng cho chỉ số điện/nước hoặc phụ phí = 0
inline bool isNonNegativeDouble(const string& str) {
    if (str.empty()) return false;
    stringstream ss(str);
    double val;
    char remain;
    if ((ss >> val) && !(ss >> remain)) {
        return val >= 0.0;
    }
    return false;
}

// Kiểm tra trạng thái cờ nhị phân: chỉ nhận "0" hoặc "1"
inline bool isBinaryStatus(const string& str) {
    return (str == "0" || str == "1");
}

// Kiểm tra chuỗi chỉ toàn chữ số (dùng cho CCCD, SĐT)
inline bool isNumericString(const string& str, size_t minLen = 1, size_t maxLen = 20) {
    if (str.length() < minLen || str.length() > maxLen) return false;
    for (char c : str) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

// Kiểm tra định dạng ngày cơ bản dd/mm/yyyy
inline bool isValidDateFormat(const string& str) {
    if (str.length() != 10) return false;
    if (str[2] != '/' || str[5] != '/') return false;

    string dStr = str.substr(0, 2);
    string mStr = str.substr(3, 2);
    string yStr = str.substr(6, 4);

    if (!isNumericString(dStr, 2, 2) || !isNumericString(mStr, 2, 2) || !isNumericString(yStr, 4, 4)) {
        return false;
    }

    int d = stoi(dStr);
    int m = stoi(mStr);
    int y = stoi(yStr);

    if (m < 1 || m > 12 || y < 1900 || y > 2100) return false;
    if (d < 1 || d > 31) return false;

    return true;
}

// Kiểm tra định dạng tháng/năm mm/yyyy
inline bool isValidMonthYearFormat(const string& str) {
    if (str.length() != 7) return false;
    if (str[2] != '/') return false;

    string mStr = str.substr(0, 2);
    string yStr = str.substr(3, 4);

    if (!isNumericString(mStr, 2, 2) || !isNumericString(yStr, 4, 4)) return false;

    int m = stoi(mStr);
    int y = stoi(yStr);
    return (m >= 1 && m <= 12 && y >= 1900 && y <= 2100);
}

inline string trimString(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

inline double safeStod(const string& str, double defaultVal = 0.0) {
    string cleaned = trimString(str);
    if (cleaned.empty()) return defaultVal;
    try {
        return stod(cleaned);
    } catch (...) {
        return defaultVal;
    }
}

inline bool isValidCodeWithPrefix(const string& str, const string& prefix,
                                size_t minDigits = 1, size_t maxDigits = 10) {
    if (str.length() <= prefix.length()) return false;
    if (str.compare(0, prefix.length(), prefix) != 0) return false;
    string suffix = str.substr(prefix.length());
    return isNumericString(suffix, minDigits, maxDigits);
}

inline time_t parseDateToTimeT(const string &dateStr)
{
    if (!isValidDateFormat(dateStr))
        return -1;

    std::tm tmInfo = {};
    tmInfo.tm_mday = stoi(dateStr.substr(0, 2));
    tmInfo.tm_mon = stoi(dateStr.substr(3, 2)) - 1;
    tmInfo.tm_year = stoi(dateStr.substr(6, 4)) - 1900;
    tmInfo.tm_isdst = -1;

    return std::mktime(&tmInfo);
}

inline int tinhSoNgayConLai(const string &ngayHetHan, const string &ngayHomNay = "")
{
    time_t targetTime = parseDateToTimeT(ngayHetHan);
    if (targetTime == -1)
        return -999999;

    time_t todayTime;
    if (!ngayHomNay.empty())
    {
        todayTime = parseDateToTimeT(ngayHomNay);
        if (todayTime == -1)
            return -999999;
    }
    else
    {
        time_t now = std::time(nullptr);
        std::tm *nowTm = std::localtime(&now);
        nowTm->tm_hour = 0;
        nowTm->tm_min = 0;
        nowTm->tm_sec = 0;
        todayTime = std::mktime(nowTm);
    }

    return static_cast<int>(std::difftime(targetTime, todayTime) / 86400.0);
}

#endif