#include "validation.hpp"

#include <cctype>
#include <cmath>
#include <ctime>
#include <limits>
#include <stdexcept>

namespace {

bool isAllDigits(const std::string& s) {
    if (s.empty()) {
        return false;
    }
    for (char ch : s) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

bool equalsIgnoreCase(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); ++i) {
        if (std::tolower(static_cast<unsigned char>(a[i])) !=
            std::tolower(static_cast<unsigned char>(b[i]))) {
            return false;
        }
    }
    return true;
}

}  // namespace

std::string trim(const std::string& text) {
    size_t start = 0;
    while (start < text.size() &&
           std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    size_t end = text.size();
    while (end > start &&
           std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(start, end - start);
}

bool isLeapYear(int year) {
    return (year % 4 == 0) && ((year % 100 != 0) || (year % 400 == 0));
}

int daysInMonth(int year, int month) {
    static const int kDays[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };
    if (month < 1 || month > 12) {
        return 0;
    }
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return kDays[month - 1];
}

int toEpochDays(int year, int month, int day) {
    // Howard Hinnant's civil-to-days algorithm (days since 1970-01-01).
    year -= (month <= 2) ? 1 : 0;
    const int era = (year >= 0 ? year : year - 399) / 400;
    const int yoe = year - era * 400;
    const int mp = month + (month > 2 ? -3 : 9);
    const int doy = (153 * mp + 2) / 5 + day - 1;
    const int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

int getTodayEpochDays() {
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    return toEpochDays(local->tm_year + 1900, local->tm_mon + 1, local->tm_mday);
}

bool parseMachineId(const std::string& raw, int& machineIndex, std::string& error) {
    std::string cleaned = trim(raw);
    if (cleaned.size() != 4 || cleaned[0] != 'M' ||
        !isAllDigits(cleaned.substr(1, 3))) {
        error = "Invalid machine ID '" + cleaned +
                "'. Expected format M001 to M100.";
        return false;
    }

    int num = (cleaned[1] - '0') * 100 +
              (cleaned[2] - '0') * 10 +
              (cleaned[3] - '0');
    if (num < 1 || num > NUM_MACHINES) {
        error = "Unknown machine ID '" + cleaned +
                "'. Valid range is M001 to M100.";
        return false;
    }

    machineIndex = num - 1;
    return true;
}

bool parseDateWithToday(const std::string& raw, int todayDays, int& dateDays,
                        std::string& cleanedDate, std::string& error) {
    std::string cleaned = trim(raw);
    if (cleaned.size() != 10 || cleaned[4] != '-' || cleaned[7] != '-' ||
        !isAllDigits(cleaned.substr(0, 4)) ||
        !isAllDigits(cleaned.substr(5, 2)) ||
        !isAllDigits(cleaned.substr(8, 2))) {
        error = "Invalid date format '" + cleaned +
                "'. Expected YYYY-MM-DD.";
        return false;
    }

    int year = std::stoi(cleaned.substr(0, 4));
    int month = std::stoi(cleaned.substr(5, 2));
    int day = std::stoi(cleaned.substr(8, 2));

    if (year < 1900) {
        error = "Invalid year in date '" + cleaned + "'. Must be 1900 or later.";
        return false;
    }
    if (month < 1 || month > 12) {
        error = "Invalid month in date '" + cleaned + "'. Must be 01 to 12.";
        return false;
    }
    int maxDay = daysInMonth(year, month);
    if (day < 1 || day > maxDay) {
        error = "Impossible calendar date '" + cleaned + "'.";
        return false;
    }

    int days = toEpochDays(year, month, day);
    if (days > todayDays) {
        error = "Future date '" + cleaned + "' is not allowed.";
        return false;
    }

    dateDays = days;
    cleanedDate = cleaned;
    return true;
}

bool parseDate(const std::string& raw, int& dateDays,
               std::string& cleanedDate, std::string& error) {
    return parseDateWithToday(raw, getTodayEpochDays(), dateDays, cleanedDate, error);
}

bool parseCategory(const std::string& raw, Category& out, std::string& error) {
    std::string cleaned = trim(raw);
    if (!stringToCategory(cleaned, out)) {
        error = "Unknown category '" + cleaned +
                "'. Allowed values: Breakdown, Preventive, Inspection.";
        return false;
    }
    return true;
}

bool validateTextField(const std::string& raw, const std::string& fieldName,
                       std::string& cleaned, std::string& error) {
    cleaned = trim(raw);
    if (cleaned.empty()) {
        error = fieldName + " cannot be empty.";
        return false;
    }
    if (cleaned.find(',') != std::string::npos) {
        error = fieldName + " cannot contain commas (use ';' to separate items).";
        return false;
    }
    return true;
}

bool validateFaultField(const std::string& raw, Category category,
                        std::string& cleaned, std::string& error) {
    if (!validateTextField(raw, "Fault", cleaned, error)) {
        return false;
    }
    if (category == Category::Breakdown && equalsIgnoreCase(cleaned, "None")) {
        error = "Fault cannot be 'None' for a Breakdown record.";
        return false;
    }
    return true;
}

bool validatePartsField(const std::string& raw, std::string& cleaned,
                        std::string& error) {
    return validateTextField(raw, "Parts", cleaned, error);
}

bool parseNonNegativeDouble(const std::string& raw, const std::string& fieldName,
                            double& out, std::string& error) {
    std::string cleaned = trim(raw);
    if (cleaned.empty()) {
        error = fieldName + " cannot be empty.";
        return false;
    }

    if (cleaned[0] == '-') {
        error = fieldName + " cannot be negative.";
        return false;
    }

    size_t i = 0;
    if (cleaned[0] == '+') {
        i = 1;
    }

    // Strict decimal syntax: rejects nan, inf, hex (0x...), scientific notation, etc.
    bool seenDigit = false;
    bool seenDot = false;
    for (; i < cleaned.size(); ++i) {
        char ch = cleaned[i];
        if (std::isdigit(static_cast<unsigned char>(ch))) {
            seenDigit = true;
        } else if (ch == '.' && !seenDot) {
            seenDot = true;
        } else {
            error = "Invalid numeric value '" + cleaned + "' for " + fieldName + ".";
            return false;
        }
    }

    if (!seenDigit) {
        error = "Invalid numeric value '" + cleaned + "' for " + fieldName + ".";
        return false;
    }

    try {
        double value = std::stod(cleaned);
        if (!std::isfinite(value) || value < 0.0) {
            error = "Invalid numeric value '" + cleaned + "' for " + fieldName + ".";
            return false;
        }
        out = value;
        return true;
    } catch (const std::exception&) {
        error = "Numeric value '" + cleaned + "' is out of range for " + fieldName + ".";
        return false;
    }
}

bool parsePositiveInt(const std::string& raw, const std::string& fieldName,
                      int& out, std::string& error) {
    std::string cleaned = trim(raw);
    if (!isAllDigits(cleaned)) {
        error = "Invalid integer value '" + cleaned + "' for " + fieldName + ".";
        return false;
    }

    try {
        long long value = std::stoll(cleaned);
        if (value <= 0 || value > std::numeric_limits<int>::max()) {
            error = fieldName + " must be a positive integer.";
            return false;
        }
        out = static_cast<int>(value);
        return true;
    } catch (const std::exception&) {
        error = "Integer value '" + cleaned + "' is out of range for " + fieldName + ".";
        return false;
    }
}
