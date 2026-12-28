#include "manager.hpp"
#include "validation.hpp"

#include <fstream>
#include <iomanip>
#include <sstream>

namespace {

constexpr int EXPECTED_CSV_COLUMNS = 8;

// Splits a CSV line strictly on ',' and returns the number of fields found.
int splitCsvLine(const std::string& line, std::string fields[EXPECTED_CSV_COLUMNS]) {
    int count = 0;
    size_t start = 0;

    while (true) {
        size_t pos = line.find(',', start);
        if (pos == std::string::npos) {
            if (count < EXPECTED_CSV_COLUMNS) {
                fields[count] = line.substr(start);
            }
            ++count;
            break;
        }
        if (count < EXPECTED_CSV_COLUMNS) {
            fields[count] = line.substr(start, pos - start);
        }
        ++count;
        start = pos + 1;
    }

    return count;
}

bool isCsvHeaderRow(const std::string fields[EXPECTED_CSV_COLUMNS]) {
    return trim(fields[0]) == "machine_id" &&
           trim(fields[1]) == "date";
}

}  // namespace

std::string MaintenanceManager::indexToMachineId(int index) {
    std::ostringstream oss;
    oss << 'M' << std::setw(3) << std::setfill('0') << (index + 1);
    return oss.str();
}

bool MaintenanceManager::addRecord(const std::string& machineIdRaw,
                                   const std::string& dateRaw,
                                   const std::string& categoryRaw,
                                   const std::string& faultRaw,
                                   const std::string& technicianRaw,
                                   const std::string& partsRaw,
                                   const std::string& downtimeRaw,
                                   const std::string& costRaw,
                                   int& assignedId,
                                   std::string& error) {
    int machineIndex = -1;
    if (!parseMachineId(machineIdRaw, machineIndex, error)) {
        return false;
    }

    int dateDays = 0;
    std::string cleanedDate;
    if (!parseDate(dateRaw, dateDays, cleanedDate, error)) {
        return false;
    }

    Category category = Category::Breakdown;
    if (!parseCategory(categoryRaw, category, error)) {
        return false;
    }

    std::string cleanedFault;
    if (!validateFaultField(faultRaw, category, cleanedFault, error)) {
        return false;
    }

    std::string cleanedTechnician;
    if (!validateTextField(technicianRaw, "Technician", cleanedTechnician, error)) {
        return false;
    }

    std::string cleanedParts;
    if (!validatePartsField(partsRaw, cleanedParts, error)) {
        return false;
    }

    double downtimeHours = 0.0;
    if (!parseNonNegativeDouble(downtimeRaw, "Downtime", downtimeHours, error)) {
        return false;
    }

    double costRupees = 0.0;
    if (!parseNonNegativeDouble(costRaw, "Cost", costRupees, error)) {
        return false;
    }

    ServiceRecord record;
    record.recordId = nextRecordId_++;
    record.machineId = indexToMachineId(machineIndex);
    record.date = cleanedDate;
    record.dateDays = dateDays;
    record.category = category;
    record.fault = cleanedFault;
    record.technician = cleanedTechnician;
    record.parts = cleanedParts;
    record.downtimeHours = downtimeHours;
    record.costRupees = costRupees;

    machines_[machineIndex].insertSorted(record);
    assignedId = record.recordId;
    return true;
}

bool MaintenanceManager::deleteRecord(const std::string& machineIdRaw,
                                      const std::string& recordIdRaw,
                                      std::string& error) {
    int machineIndex = -1;
    if (!parseMachineId(machineIdRaw, machineIndex, error)) {
        return false;
    }

    int recordId = 0;
    if (!parsePositiveInt(recordIdRaw, "Record ID", recordId, error)) {
        return false;
    }

    if (!machines_[machineIndex].deleteById(recordId)) {
        error = "Record ID " + std::to_string(recordId) +
                " not found for machine " + indexToMachineId(machineIndex) + ".";
        return false;
    }
    return true;
}

bool MaintenanceManager::getLatestService(const std::string& machineIdRaw,
                                          ServiceRecord& out,
                                          std::string& error) const {
    int machineIndex = -1;
    if (!parseMachineId(machineIdRaw, machineIndex, error)) {
        return false;
    }

    if (!machines_[machineIndex].getLatest(out)) {
        error = "No maintenance records found for machine " +
                indexToMachineId(machineIndex) + ".";
        return false;
    }
    return true;
}

const DoublyLinkedList* MaintenanceManager::getMachineList(
    const std::string& machineIdRaw,
    std::string& error) const {
    int machineIndex = -1;
    if (!parseMachineId(machineIdRaw, machineIndex, error)) {
        return nullptr;
    }
    return &machines_[machineIndex];
}

bool MaintenanceManager::getMachineTotals(const std::string& machineIdRaw,
                                          MachineTotals& out,
                                          std::string& error) const {
    int machineIndex = -1;
    if (!parseMachineId(machineIdRaw, machineIndex, error)) {
        return false;
    }

    const DoublyLinkedList& list = machines_[machineIndex];
    out.recordCount = list.getSize();
    out.totalDowntime = list.totalDowntime();
    out.totalCost = list.totalCost();
    out.frequentBreakdown = list.hasFrequentBreakdowns();
    return true;
}

MachineTotals MaintenanceManager::getFactoryTotals() const {
    MachineTotals totals;
    for (int i = 0; i < NUM_MACHINES; ++i) {
        totals.recordCount += machines_[i].getSize();
        totals.totalDowntime += machines_[i].totalDowntime();
        totals.totalCost += machines_[i].totalCost();
        if (machines_[i].hasFrequentBreakdowns()) {
            totals.frequentBreakdown = true;
        }
    }
    return totals;
}

bool MaintenanceManager::loadFromCsv(const std::string& filePath,
                                     int& loadedCount,
                                     int& skippedCount,
                                     std::ostream& errOut) {
    loadedCount = 0;
    skippedCount = 0;

    std::ifstream in(filePath);
    if (!in.is_open()) {
        errOut << "Error: Could not open CSV file '" << filePath << "'.\n";
        return false;
    }

    std::string line;
    int lineNumber = 0;
    while (std::getline(in, line)) {
        ++lineNumber;

        // Strip trailing CR for Windows line endings.
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (trim(line).empty()) {
            continue;
        }

        std::string fields[EXPECTED_CSV_COLUMNS];
        int colCount = splitCsvLine(line, fields);

        if (colCount != EXPECTED_CSV_COLUMNS) {
            errOut << "Line " << lineNumber << " skipped: expected "
                   << EXPECTED_CSV_COLUMNS << " columns, got " << colCount << ".\n";
            ++skippedCount;
            continue;
        }

        if (lineNumber == 1 && isCsvHeaderRow(fields)) {
            continue;
        }

        int assignedId = 0;
        std::string error;
        if (addRecord(fields[0], fields[1], fields[2], fields[3],
                      fields[4], fields[5], fields[6], fields[7],
                      assignedId, error)) {
            ++loadedCount;
        } else {
            errOut << "Line " << lineNumber << " skipped: " << error << "\n";
            ++skippedCount;
        }
    }

    return true;
}

bool MaintenanceManager::writeMaintenanceHistoryReport(const std::string& filePath,
                                                       std::string& error) const {
    std::ofstream out(filePath);
    if (!out.is_open()) {
        error = "Could not open report file '" + filePath + "' for writing.";
        return false;
    }

    out << "========================================\n";
    out << "  MACHINE MAINTENANCE HISTORY REPORT\n";
    out << "========================================\n\n";

    int machinesWithRecords = 0;
    for (int i = 0; i < NUM_MACHINES; ++i) {
        const DoublyLinkedList& list = machines_[i];
        if (list.isEmpty()) {
            continue;
        }
        ++machinesWithRecords;

        out << "Machine " << indexToMachineId(i)
            << " (" << list.getSize() << " record(s))";
        if (list.hasFrequentBreakdowns()) {
            out << " [FREQUENT BREAKDOWNS: >= "
                << FREQUENT_BREAKDOWN_MIN_COUNT << " in "
                << FREQUENT_BREAKDOWN_WINDOW_DAYS << " days]";
        }
        out << "\n";

        const DoublyNode* curr = list.getHead();
        while (curr != nullptr) {
            out << "  " << formatRecord(curr->data) << "\n";
            curr = curr->next;
        }
        out << "\n";
    }

    out << "Summary: " << machinesWithRecords << " of " << NUM_MACHINES
        << " machines have recorded maintenance history.\n";
    return true;
}

bool MaintenanceManager::writeCostReport(const std::string& filePath,
                                         std::string& error) const {
    std::ofstream out(filePath);
    if (!out.is_open()) {
        error = "Could not open report file '" + filePath + "' for writing.";
        return false;
    }

    out << std::fixed << std::setprecision(2);
    out << "====================================================================\n";
    out << "                     MAINTENANCE COST REPORT\n";
    out << "====================================================================\n";
    out << std::left
        << std::setw(10) << "Machine"
        << std::setw(10) << "Records"
        << std::setw(16) << "Downtime (hrs)"
        << std::setw(16) << "Cost (Rs.)"
        << "Frequent Breakdown?\n";
    out << "--------------------------------------------------------------------\n";

    for (int i = 0; i < NUM_MACHINES; ++i) {
        const DoublyLinkedList& list = machines_[i];
        if (list.isEmpty()) {
            continue;
        }
        out << std::left
            << std::setw(10) << indexToMachineId(i)
            << std::setw(10) << list.getSize()
            << std::setw(16) << list.totalDowntime()
            << std::setw(16) << list.totalCost()
            << (list.hasFrequentBreakdowns() ? "YES" : "No") << "\n";
    }

    MachineTotals factory = getFactoryTotals();
    out << "--------------------------------------------------------------------\n";
    out << std::left
        << std::setw(10) << "TOTAL"
        << std::setw(10) << factory.recordCount
        << std::setw(16) << factory.totalDowntime
        << std::setw(16) << factory.totalCost
        << (factory.frequentBreakdown ? "YES (some machines)" : "No") << "\n";
    out << "====================================================================\n";
    return true;
}
