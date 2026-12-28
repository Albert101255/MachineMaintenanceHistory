#include "record.hpp"

#include <iomanip>
#include <sstream>

std::string categoryToString(Category category) {
    switch (category) {
        case Category::Breakdown:
            return "Breakdown";
        case Category::Preventive:
            return "Preventive";
        case Category::Inspection:
            return "Inspection";
    }
    return "Unknown";
}

bool stringToCategory(const std::string& text, Category& out) {
    if (text == "Breakdown") {
        out = Category::Breakdown;
        return true;
    }
    if (text == "Preventive") {
        out = Category::Preventive;
        return true;
    }
    if (text == "Inspection") {
        out = Category::Inspection;
        return true;
    }
    return false;
}

std::string formatRecord(const ServiceRecord& record) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << "[ID #" << record.recordId << "] "
        << record.machineId << " | "
        << record.date << " | "
        << categoryToString(record.category) << " | "
        << "Fault: " << record.fault << " | "
        << "Tech: " << record.technician << " | "
        << "Parts: " << record.parts << " | "
        << "Downtime: " << record.downtimeHours << " hrs | "
        << "Cost: Rs. " << record.costRupees;
    return oss.str();
}
