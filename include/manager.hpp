#ifndef MANAGER_HPP
#define MANAGER_HPP

#include "doubly_list.hpp"
#include "record.hpp"

#include <ostream>
#include <string>

struct MachineTotals {
    size_t recordCount = 0;
    double totalDowntime = 0.0;
    double totalCost = 0.0;
    bool frequentBreakdown = false;
};

class MaintenanceManager {
public:
    MaintenanceManager() = default;

    // Disable copying because the manager owns 100 non-copyable DoublyLinkedLists.
    MaintenanceManager(const MaintenanceManager&) = delete;
    MaintenanceManager& operator=(const MaintenanceManager&) = delete;

    // Validates all fields, assigns a unique recordId, and inserts in chronological order.
    bool addRecord(const std::string& machineIdRaw,
                   const std::string& dateRaw,
                   const std::string& categoryRaw,
                   const std::string& faultRaw,
                   const std::string& technicianRaw,
                   const std::string& partsRaw,
                   const std::string& downtimeRaw,
                   const std::string& costRaw,
                   int& assignedId,
                   std::string& error);

    // Deletes a specific record using both machine ID and unique record ID.
    bool deleteRecord(const std::string& machineIdRaw,
                      const std::string& recordIdRaw,
                      std::string& error);

    // Retrieves the latest (tail) service record for a machine.
    bool getLatestService(const std::string& machineIdRaw,
                          ServiceRecord& out,
                          std::string& error) const;

    // Read-only access to one machine's doubly linked list for interactive navigation.
    const DoublyLinkedList* getMachineList(const std::string& machineIdRaw,
                                           std::string& error) const;

    // Calculates per-machine and factory-wide totals.
    bool getMachineTotals(const std::string& machineIdRaw,
                          MachineTotals& out,
                          std::string& error) const;
    MachineTotals getFactoryTotals() const;

    // Loads records from a CSV file, skipping and reporting bad rows without crashing.
    // Expected columns (8): machine_id,date,category,fault,technician,parts,downtime_hours,cost_rupees
    bool loadFromCsv(const std::string& filePath,
                     int& loadedCount,
                     int& skippedCount,
                     std::ostream& errOut);

    // Report writers.
    bool writeMaintenanceHistoryReport(const std::string& filePath,
                                       std::string& error) const;
    bool writeCostReport(const std::string& filePath,
                         std::string& error) const;

    static std::string indexToMachineId(int index);

private:
    DoublyLinkedList machines_[NUM_MACHINES];
    int nextRecordId_ = 1;
};

#endif
