#ifndef RECORD_HPP
#define RECORD_HPP

#include <string>

constexpr int NUM_MACHINES = 100;
constexpr int FREQUENT_BREAKDOWN_MIN_COUNT = 3;
constexpr int FREQUENT_BREAKDOWN_WINDOW_DAYS = 90;

enum class Category {
    Breakdown,
    Preventive,
    Inspection
};

struct ServiceRecord {
    int recordId = 0;
    std::string machineId;
    std::string date;       // YYYY-MM-DD
    int dateDays = 0;       // Days since 1970-01-01 (used for all comparisons)
    Category category = Category::Breakdown;
    std::string fault;
    std::string technician;
    std::string parts;
    double downtimeHours = 0.0;
    double costRupees = 0.0;
};

std::string categoryToString(Category category);
bool stringToCategory(const std::string& text, Category& out);
std::string formatRecord(const ServiceRecord& record);

#endif
