#include "doubly_list.hpp"
#include "record.hpp"
#include "singly_list.hpp"
#include "validation.hpp"

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>

namespace {

using Clock = std::chrono::steady_clock;

constexpr int kSizes[3] = {1000, 10000, 100000};
constexpr int kRepeats = 5;
constexpr int kInsertOps = 200;
constexpr int kDeleteOps = 200;
constexpr int kLatestLookups = 100000;
constexpr unsigned int kSeed = 42;

double medianOf(double values[kRepeats]) {
    std::sort(values, values + kRepeats);
    return values[kRepeats / 2];
}

double elapsedMs(Clock::time_point start, Clock::time_point end) {
    return std::chrono::duration<double, std::milli>(end - start).count();
}

ServiceRecord makeBenchRecord(int id, int dateDays, Category cat) {
    ServiceRecord r;
    r.recordId = id;
    r.machineId = "M001";
    r.date = "2020-01-01";
    r.dateDays = dateDays;
    r.category = cat;
    r.fault = (cat == Category::Breakdown) ? "Fault" : "None";
    r.technician = "Tech";
    r.parts = "None";
    r.downtimeHours = 1.0;
    r.costRupees = 100.0;
    return r;
}

template <typename ListT>
void populateSorted(ListT& list, int n, int baseDays) {
    for (int i = 0; i < n; ++i) {
        Category cat = (i % 10 == 0) ? Category::Breakdown : Category::Preventive;
        list.append(makeBenchRecord(i + 1, baseDays + i, cat));
    }
}

void printRow(const std::string& op, double dllMs, double sllMs) {
    std::cout << std::left << std::setw(34) << op
              << std::right << std::fixed << std::setprecision(4)
              << std::setw(14) << dllMs
              << std::setw(14) << sllMs << "\n";
}

void runForSize(int n) {
    const int baseDays = toEpochDays(1800, 1, 1);

    // Pre-generate identical random inputs for both lists using fixed seed.
    std::mt19937 rng(kSeed + static_cast<unsigned int>(n));
    int fivePct = std::max(1, n / 20);
    std::uniform_int_distribution<int> recentDist(n - fivePct, n - 1);
    std::uniform_int_distribution<int> oldDist(0, fivePct - 1);
    std::uniform_int_distribution<int> idDist(1, n);

    int* recentOffsets = new int[kInsertOps];
    int* oldOffsets = new int[kInsertOps];
    int* deleteIds = new int[kDeleteOps];
    for (int i = 0; i < kInsertOps; ++i) {
        recentOffsets[i] = recentDist(rng);
        oldOffsets[i] = oldDist(rng);
    }
    for (int i = 0; i < kDeleteOps; ++i) {
        deleteIds[i] = idDist(rng);
    }

    double dllAppend[kRepeats]{}, sllAppend[kRepeats]{};
    double dllInsertRecent[kRepeats]{}, sllInsertRecent[kRepeats]{};
    double dllInsertOld[kRepeats]{}, sllInsertOld[kRepeats]{};
    double dllDelete[kRepeats]{}, sllDelete[kRepeats]{};
    double dllLatest[kRepeats]{}, sllLatest[kRepeats]{};
    double dllFwd[kRepeats]{}, sllFwd[kRepeats]{};
    double dllBack[kRepeats]{}, sllBack[kRepeats]{};

    volatile int sink = 0;

    for (int r = 0; r < kRepeats; ++r) {
        // 1. Append N records.
        {
            DoublyLinkedList dll;
            auto t0 = Clock::now();
            populateSorted(dll, n, baseDays);
            auto t1 = Clock::now();
            dllAppend[r] = elapsedMs(t0, t1);

            SinglyLinkedList sll;
            t0 = Clock::now();
            populateSorted(sll, n, baseDays);
            t1 = Clock::now();
            sllAppend[r] = elapsedMs(t0, t1);
        }

        // 2a. Recent backdated chronological inserts (newest 5%).
        {
            DoublyLinkedList dll;
            populateSorted(dll, n, baseDays);
            auto t0 = Clock::now();
            for (int i = 0; i < kInsertOps; ++i) {
                dll.insertSorted(makeBenchRecord(n + i + 1, baseDays + recentOffsets[i], Category::Breakdown));
            }
            auto t1 = Clock::now();
            dllInsertRecent[r] = elapsedMs(t0, t1);

            SinglyLinkedList sll;
            populateSorted(sll, n, baseDays);
            t0 = Clock::now();
            for (int i = 0; i < kInsertOps; ++i) {
                sll.insertSorted(makeBenchRecord(n + i + 1, baseDays + recentOffsets[i], Category::Breakdown));
            }
            t1 = Clock::now();
            sllInsertRecent[r] = elapsedMs(t0, t1);
        }

        // 2b. Old backdated chronological inserts (oldest 5%).
        {
            DoublyLinkedList dll;
            populateSorted(dll, n, baseDays);
            auto t0 = Clock::now();
            for (int i = 0; i < kInsertOps; ++i) {
                dll.insertSorted(makeBenchRecord(n + i + 1, baseDays + oldOffsets[i], Category::Breakdown));
            }
            auto t1 = Clock::now();
            dllInsertOld[r] = elapsedMs(t0, t1);

            SinglyLinkedList sll;
            populateSorted(sll, n, baseDays);
            t0 = Clock::now();
            for (int i = 0; i < kInsertOps; ++i) {
                sll.insertSorted(makeBenchRecord(n + i + 1, baseDays + oldOffsets[i], Category::Breakdown));
            }
            t1 = Clock::now();
            sllInsertOld[r] = elapsedMs(t0, t1);
        }

        // 3. Delete by record ID (same random IDs).
        {
            DoublyLinkedList dll;
            populateSorted(dll, n, baseDays);
            auto t0 = Clock::now();
            for (int i = 0; i < kDeleteOps; ++i) {
                dll.deleteById(deleteIds[i]);
            }
            auto t1 = Clock::now();
            dllDelete[r] = elapsedMs(t0, t1);

            SinglyLinkedList sll;
            populateSorted(sll, n, baseDays);
            t0 = Clock::now();
            for (int i = 0; i < kDeleteOps; ++i) {
                sll.deleteById(deleteIds[i]);
            }
            t1 = Clock::now();
            sllDelete[r] = elapsedMs(t0, t1);
        }

        // 4, 5, 6. Latest lookup, forward traversal, backward traversal.
        {
            DoublyLinkedList dll;
            SinglyLinkedList sll;
            populateSorted(dll, n, baseDays);
            populateSorted(sll, n, baseDays);

            ServiceRecord out;
            auto t0 = Clock::now();
            for (int i = 0; i < kLatestLookups; ++i) {
                dll.getLatest(out);
                sink = out.recordId;
            }
            auto t1 = Clock::now();
            dllLatest[r] = elapsedMs(t0, t1);

            t0 = Clock::now();
            for (int i = 0; i < kLatestLookups; ++i) {
                sll.getLatest(out);
                sink = out.recordId;
            }
            t1 = Clock::now();
            sllLatest[r] = elapsedMs(t0, t1);

            // Forward traversal.
            int localSum = 0;
            t0 = Clock::now();
            for (const DoublyNode* c = dll.getHead(); c != nullptr; c = c->next) {
                localSum += c->data.recordId;
            }
            t1 = Clock::now();
            sink = localSum;
            dllFwd[r] = elapsedMs(t0, t1);

            localSum = 0;
            t0 = Clock::now();
            for (const SinglyNode* c = sll.getHead(); c != nullptr; c = c->next) {
                localSum += c->data.recordId;
            }
            t1 = Clock::now();
            sink = localSum;
            sllFwd[r] = elapsedMs(t0, t1);

            // Backward traversal.
            localSum = 0;
            t0 = Clock::now();
            for (const DoublyNode* c = dll.getTail(); c != nullptr; c = c->prev) {
                localSum += c->data.recordId;
            }
            t1 = Clock::now();
            sink = localSum;
            dllBack[r] = elapsedMs(t0, t1);

            localSum = 0;
            t0 = Clock::now();
            sll.forEachBackward([&](const ServiceRecord& rec) {
                localSum += rec.recordId;
            });
            t1 = Clock::now();
            sink = localSum;
            sllBack[r] = elapsedMs(t0, t1);
        }
    }

    (void)sink;

    std::cout << "\n=== N = " << n << " records (median of " << kRepeats
              << " runs, ms) ===\n";
    std::cout << std::left << std::setw(34) << "Operation"
              << std::right << std::setw(14) << "Doubly (ms)"
              << std::setw(14) << "Singly (ms)" << "\n";
    std::cout << std::string(62, '-') << "\n";
    printRow("Append (N records)", medianOf(dllAppend), medianOf(sllAppend));
    printRow("Insert recent backdated (200x)", medianOf(dllInsertRecent), medianOf(sllInsertRecent));
    printRow("Insert old backdated (200x)", medianOf(dllInsertOld), medianOf(sllInsertOld));
    printRow("Delete by record ID (200x)", medianOf(dllDelete), medianOf(sllDelete));
    printRow("Latest lookup (100,000x)", medianOf(dllLatest), medianOf(sllLatest));
    printRow("Forward traversal (N)", medianOf(dllFwd), medianOf(sllFwd));
    printRow("Backward traversal (N)", medianOf(dllBack), medianOf(sllBack));

    size_t dllBytes = sizeof(DoublyNode) * static_cast<size_t>(n);
    size_t sllBytes = sizeof(SinglyNode) * static_cast<size_t>(n);
    size_t sllBackTemp = sizeof(const SinglyNode*) * static_cast<size_t>(n);
    std::cout << std::string(62, '-') << "\n";
    std::cout << "Memory (nodes only): Doubly = " << dllBytes
              << " bytes (" << (static_cast<double>(dllBytes) / 1024.0) << " KiB)"
              << " | Singly = " << sllBytes
              << " bytes (" << (static_cast<double>(sllBytes) / 1024.0) << " KiB)\n";
    std::cout << "Extra temp memory for Singly backward traversal: "
              << sllBackTemp << " bytes (" << (static_cast<double>(sllBackTemp) / 1024.0) << " KiB)\n";

    delete[] recentOffsets;
    delete[] oldOffsets;
    delete[] deleteIds;
}

}  // namespace

int main() {
    std::cout << "Benchmark: DoublyLinkedList vs SinglyLinkedList\n"
              << "Seed: " << kSeed << " | Repeats: " << kRepeats
              << " | sizeof(DoublyNode)=" << sizeof(DoublyNode)
              << " bytes | sizeof(SinglyNode)=" << sizeof(SinglyNode)
              << " bytes\n";

    for (int i = 0; i < 3; ++i) {
        runForSize(kSizes[i]);
    }
    return 0;
}
