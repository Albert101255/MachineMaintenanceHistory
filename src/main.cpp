#include "manager.hpp"
#include "validation.hpp"

#include <iomanip>
#include <iostream>
#include <string>

namespace {

std::string promptLine(const std::string& label) {
    std::cout << label;
    std::string input;
    if (!std::getline(std::cin, input)) {
        return "";
    }
    return input;
}

void printMenu() {
    std::cout << "\n=== Machine Maintenance History (Q12) ===\n"
              << "1. Add service record (supports backdated dates)\n"
              << "2. Navigate machine history (Next / Prev / Latest / Quit)\n"
              << "3. View latest service for a machine\n"
              << "4. Delete a record (by Machine ID and Record ID)\n"
              << "5. Show machine cost and downtime totals\n"
              << "6. Show factory-wide totals\n"
              << "7. Show frequent breakdown machines\n"
              << "8. Load records from CSV file\n"
              << "9. Generate history and cost reports\n"
              << "10. Exit\n";
}

void navigateMachine(const MaintenanceManager& manager) {
    std::string machineId = promptLine("Machine ID (M001-M100): ");
    std::string error;
    const DoublyLinkedList* list = manager.getMachineList(machineId, error);
    if (list == nullptr) {
        std::cout << "Error: " << error << "\n";
        return;
    }
    if (list->isEmpty()) {
        std::cout << "No maintenance records for this machine.\n";
        return;
    }

    const DoublyNode* curr = list->getTail();
    std::cout << "\nShowing latest record:\n  " << formatRecord(curr->data) << "\n";

    while (true) {
        std::string rawCmd = promptLine("[N]ext, [P]revious, [L]atest, [Q]uit: ");
        if (!std::cin) {
            std::cout << "\n";
            break;
        }
        std::string cmd = trim(rawCmd);
        if (cmd.empty()) {
            continue;
        }
        char ch = static_cast<char>(std::tolower(static_cast<unsigned char>(cmd[0])));
        if (cmd.size() != 1) {
            std::cout << "Invalid choice. Enter N, P, L, or Q.\n";
            continue;
        }

        if (ch == 'n') {
            if (curr->next == nullptr) {
                std::cout << "Already at the newest (end) record.\n";
            } else {
                curr = curr->next;
                std::cout << "  " << formatRecord(curr->data) << "\n";
            }
        } else if (ch == 'p') {
            if (curr->prev == nullptr) {
                std::cout << "Already at the oldest (beginning) record.\n";
            } else {
                curr = curr->prev;
                std::cout << "  " << formatRecord(curr->data) << "\n";
            }
        } else if (ch == 'l') {
            curr = list->getTail();
            std::cout << "Latest record:\n  " << formatRecord(curr->data) << "\n";
        } else if (ch == 'q') {
            break;
        } else {
            std::cout << "Invalid choice. Enter N, P, L, or Q.\n";
        }
    }
}

void handleAdd(MaintenanceManager& manager) {
    std::string machineId = promptLine("Machine ID (M001-M100): ");
    std::string date = promptLine("Date (YYYY-MM-DD): ");
    std::string category = promptLine("Category (Breakdown/Preventive/Inspection): ");
    std::string fault = promptLine("Fault (None allowed for Preventive/Inspection): ");
    std::string technician = promptLine("Technician: ");
    std::string parts = promptLine("Parts (use ';' to separate, or None): ");
    std::string downtime = promptLine("Downtime (hours): ");
    std::string cost = promptLine("Cost (Rs.): ");

    int assignedId = 0;
    std::string error;
    if (manager.addRecord(machineId, date, category, fault, technician,
                          parts, downtime, cost, assignedId, error)) {
        std::cout << "Record added successfully with ID #" << assignedId << ".\n";
    } else {
        std::cout << "Error: " << error << "\n";
    }
}

void handleDelete(MaintenanceManager& manager) {
    std::string machineId = promptLine("Machine ID (M001-M100): ");
    std::string recordId = promptLine("Record ID to delete: ");
    std::string error;
    if (manager.deleteRecord(machineId, recordId, error)) {
        std::cout << "Record deleted successfully.\n";
    } else {
        std::cout << "Error: " << error << "\n";
    }
}

void handleLatest(const MaintenanceManager& manager) {
    std::string machineId = promptLine("Machine ID (M001-M100): ");
    ServiceRecord latest;
    std::string error;
    if (manager.getLatestService(machineId, latest, error)) {
        std::cout << "Latest service:\n  " << formatRecord(latest) << "\n";
    } else {
        std::cout << "Error: " << error << "\n";
    }
}

void handleMachineTotals(const MaintenanceManager& manager) {
    std::string machineId = promptLine("Machine ID (M001-M100): ");
    MachineTotals totals;
    std::string error;
    if (!manager.getMachineTotals(machineId, totals, error)) {
        std::cout << "Error: " << error << "\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(2)
              << "Records: " << totals.recordCount
              << " | Total Downtime: " << totals.totalDowntime << " hrs"
              << " | Total Cost: Rs. " << totals.totalCost
              << " | Frequent Breakdowns: "
              << (totals.frequentBreakdown ? "YES" : "No") << "\n";
}

void handleFactoryTotals(const MaintenanceManager& manager) {
    MachineTotals totals = manager.getFactoryTotals();
    std::cout << std::fixed << std::setprecision(2)
              << "Factory Totals -> Records: " << totals.recordCount
              << " | Downtime: " << totals.totalDowntime << " hrs"
              << " | Cost: Rs. " << totals.totalCost << "\n";
}

void handleFrequentBreakdowns(const MaintenanceManager& manager) {
    std::cout << "Machines with >= " << FREQUENT_BREAKDOWN_MIN_COUNT
              << " Breakdown records within " << FREQUENT_BREAKDOWN_WINDOW_DAYS
              << " days:\n";
    int flagged = 0;
    for (int i = 0; i < NUM_MACHINES; ++i) {
        std::string id = MaintenanceManager::indexToMachineId(i);
        MachineTotals totals;
        std::string err;
        if (manager.getMachineTotals(id, totals, err) && totals.frequentBreakdown) {
            std::cout << "  " << id << " (" << totals.recordCount
                      << " total records, Rs. " << std::fixed << std::setprecision(2)
                      << totals.totalCost << ")\n";
            ++flagged;
        }
    }
    if (flagged == 0) {
        std::cout << "  None.\n";
    }
}

void handleCsvLoad(MaintenanceManager& manager) {
    std::string path = promptLine("CSV path [data/sample_records.csv]: ");
    if (trim(path).empty()) {
        path = "data/sample_records.csv";
    }
    int loaded = 0;
    int skipped = 0;
    if (manager.loadFromCsv(path, loaded, skipped, std::cout)) {
        std::cout << "CSV load complete: " << loaded << " loaded, "
                  << skipped << " skipped.\n";
    }
}

void handleReports(const MaintenanceManager& manager) {
    std::string error;
    if (!manager.writeMaintenanceHistoryReport("reports/maintenance_history.txt", error)) {
        std::cout << "Error: " << error << "\n";
        return;
    }
    if (!manager.writeCostReport("reports/cost_report.txt", error)) {
        std::cout << "Error: " << error << "\n";
        return;
    }
    std::cout << "Reports written to reports/maintenance_history.txt and reports/cost_report.txt\n";
}

}  // namespace

int main() {
    MaintenanceManager manager;

    while (true) {
        printMenu();
        std::string rawChoice = promptLine("Select option (1-10): ");
        if (std::cin.eof()) {
            std::cout << "\nExiting.\n";
            break;
        }

        int choice = 0;
        std::string error;
        if (!parsePositiveInt(rawChoice, "Menu option", choice, error) || choice > 10) {
            std::cout << "Invalid choice. Please enter a number from 1 to 10.\n";
            continue;
        }

        switch (choice) {
            case 1: handleAdd(manager); break;
            case 2: navigateMachine(manager); break;
            case 3: handleLatest(manager); break;
            case 4: handleDelete(manager); break;
            case 5: handleMachineTotals(manager); break;
            case 6: handleFactoryTotals(manager); break;
            case 7: handleFrequentBreakdowns(manager); break;
            case 8: handleCsvLoad(manager); break;
            case 9: handleReports(manager); break;
            case 10:
                std::cout << "Goodbye.\n";
                return 0;
        }
    }

    return 0;
}
