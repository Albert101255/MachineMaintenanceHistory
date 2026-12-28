#include "doubly_list.hpp"
#include "manager.hpp"
#include "record.hpp"
#include "singly_list.hpp"
#include "validation.hpp"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace {

ServiceRecord makeRecord(int id, const std::string& machineId, int year, int month,
                         int day, Category category, double downtime = 1.0,
                         double cost = 100.0) {
    ServiceRecord r;
    r.recordId = id;
    r.machineId = machineId;
    std::string y = std::to_string(year);
    std::string m = (month < 10 ? "0" : "") + std::to_string(month);
    std::string d = (day < 10 ? "0" : "") + std::to_string(day);
    r.date = y + "-" + m + "-" + d;
    r.dateDays = toEpochDays(year, month, day);
    r.category = category;
    r.fault = (category == Category::Breakdown) ? "Motor fault" : "None";
    r.technician = "Arjun";
    r.parts = "None";
    r.downtimeHours = downtime;
    r.costRupees = cost;
    return r;
}

// Verifies head/tail/prev/next link consistency, non-decreasing dateDays,
// and exact forward + backward ID order against expectedIds.
void verifyDoublyInvariants(const DoublyLinkedList& list,
                            const int* expectedIds, size_t expectedCount) {
    assert(list.getSize() == expectedCount);
    assert(list.isEmpty() == (expectedCount == 0));

    if (expectedCount == 0) {
        assert(list.getHead() == nullptr);
        assert(list.getTail() == nullptr);
        return;
    }

    assert(list.getHead() != nullptr);
    assert(list.getTail() != nullptr);
    assert(list.getHead()->prev == nullptr);
    assert(list.getTail()->next == nullptr);

    // Forward pass.
    const DoublyNode* curr = list.getHead();
    const DoublyNode* prev = nullptr;
    size_t count = 0;
    while (curr != nullptr) {
        assert(curr->prev == prev);
        if (prev != nullptr) {
            assert(prev->data.dateDays <= curr->data.dateDays);
        }
        assert(count < expectedCount);
        assert(curr->data.recordId == expectedIds[count]);
        prev = curr;
        curr = curr->next;
        ++count;
    }
    assert(count == expectedCount);
    assert(prev == list.getTail());

    // Backward pass.
    curr = list.getTail();
    const DoublyNode* next = nullptr;
    count = expectedCount;
    while (curr != nullptr) {
        assert(curr->next == next);
        assert(count > 0);
        --count;
        assert(curr->data.recordId == expectedIds[count]);
        next = curr;
        curr = curr->prev;
    }
    assert(count == 0);
    assert(next == list.getHead());
}

void testValidation() {
    std::string err;
    std::string cleaned;
    int idx = -1;
    int days = 0;
    double val = 0.0;
    int id = 0;
    Category cat = Category::Breakdown;

    // Machine IDs.
    assert(parseMachineId("M001", idx, err) && idx == 0);
    assert(parseMachineId(" M100 ", idx, err) && idx == 99);
    assert(parseMachineId("M042", idx, err) && idx == 41);
    assert(!parseMachineId("M000", idx, err));
    assert(!parseMachineId("M101", idx, err));
    assert(!parseMachineId("m001", idx, err));
    assert(!parseMachineId("M01", idx, err));
    assert(!parseMachineId("M0001", idx, err));
    assert(!parseMachineId("", idx, err));

    // Dates (fixed "today" = 2026-12-28 for deterministic testing).
    const int today = toEpochDays(2026, 12, 28);
    assert(isLeapYear(2000));
    assert(isLeapYear(2024));
    assert(!isLeapYear(1900));
    assert(!isLeapYear(2023));

    assert(parseDateWithToday("2024-02-29", today, days, cleaned, err));
    assert(parseDateWithToday("2000-02-29", today, days, cleaned, err));
    assert(parseDateWithToday("2026-12-28", today, days, cleaned, err));
    assert(!parseDateWithToday("2026-12-29", today, days, cleaned, err));  // future
    assert(!parseDateWithToday("2023-02-29", today, days, cleaned, err));  // non-leap
    assert(!parseDateWithToday("1900-02-29", today, days, cleaned, err));  // century non-leap
    assert(!parseDateWithToday("2024-04-31", today, days, cleaned, err));  // April has 30
    assert(!parseDateWithToday("2024-13-01", today, days, cleaned, err));  // month 13
    assert(!parseDateWithToday("2024-00-10", today, days, cleaned, err));  // month 0
    assert(!parseDateWithToday("24-01-01", today, days, cleaned, err));    // bad format
    assert(!parseDateWithToday("2024/01/01", today, days, cleaned, err));  // bad sep

    // Exact day difference check.
    assert(toEpochDays(2024, 3, 1) - toEpochDays(2024, 2, 28) == 2);
    assert(toEpochDays(2023, 3, 1) - toEpochDays(2023, 2, 28) == 1);

    // Categories.
    assert(parseCategory("Breakdown", cat, err) && cat == Category::Breakdown);
    assert(parseCategory(" Preventive ", cat, err) && cat == Category::Preventive);
    assert(parseCategory("Inspection", cat, err) && cat == Category::Inspection);
    assert(!parseCategory("Repair", cat, err));
    assert(!parseCategory("", cat, err));

    // Text fields, commas, semicolons, and "None".
    assert(validateTextField("Arjun", "Technician", cleaned, err));
    assert(!validateTextField("   ", "Technician", cleaned, err));
    assert(!validateTextField("Bearing, Seal", "Parts", cleaned, err));
    assert(validatePartsField("Bearing; Seal", cleaned, err));
    assert(validatePartsField("None", cleaned, err));

    assert(validateFaultField("None", Category::Preventive, cleaned, err));
    assert(validateFaultField("None", Category::Inspection, cleaned, err));
    assert(!validateFaultField("None", Category::Breakdown, cleaned, err));
    assert(!validateFaultField("none", Category::Breakdown, cleaned, err));
    assert(validateFaultField("Overheating", Category::Breakdown, cleaned, err));

    // Numeric input: reject negative, nan, inf, hex, scientific notation, junk.
    assert(parseNonNegativeDouble("0", "Cost", val, err) && val == 0.0);
    assert(parseNonNegativeDouble("125.75", "Cost", val, err) && std::fabs(val - 125.75) < 1e-9);
    assert(parseNonNegativeDouble("+5", "Downtime", val, err) && val == 5.0);
    assert(!parseNonNegativeDouble("-1", "Cost", val, err));
    assert(!parseNonNegativeDouble("-0.01", "Downtime", val, err));
    assert(!parseNonNegativeDouble("nan", "Cost", val, err));
    assert(!parseNonNegativeDouble("NaN", "Cost", val, err));
    assert(!parseNonNegativeDouble("inf", "Cost", val, err));
    assert(!parseNonNegativeDouble("-inf", "Cost", val, err));
    assert(!parseNonNegativeDouble("0x10", "Cost", val, err));
    assert(!parseNonNegativeDouble("0XFF", "Cost", val, err));
    assert(!parseNonNegativeDouble("1e5", "Cost", val, err));
    assert(!parseNonNegativeDouble("12abc", "Cost", val, err));
    assert(!parseNonNegativeDouble(".", "Cost", val, err));
    assert(!parseNonNegativeDouble(std::string(400, '9'), "Cost", val, err));
    assert(!parseNonNegativeDouble("", "Cost", val, err));

    // Positive integers.
    assert(parsePositiveInt("1", "ID", id, err) && id == 1);
    assert(parsePositiveInt(" 42 ", "ID", id, err) && id == 42);
    assert(!parsePositiveInt("0", "ID", id, err));
    assert(!parsePositiveInt("-5", "ID", id, err));
    assert(!parsePositiveInt("3a", "ID", id, err));
    assert(!parsePositiveInt("", "ID", id, err));

    std::cout << "[PASS] Validation tests\n";
}

void testEmptyAndSingleRecord() {
    DoublyLinkedList list;
    ServiceRecord latest;

    verifyDoublyInvariants(list, nullptr, 0);
    assert(!list.getLatest(latest));
    assert(!list.deleteById(1));
    assert(list.totalCost() == 0.0);
    assert(list.totalDowntime() == 0.0);
    assert(!list.hasFrequentBreakdowns());

    list.insertSorted(makeRecord(1, "M001", 2026, 5, 10, Category::Preventive, 2.5, 500.0));
    const int one[1] = {1};
    verifyDoublyInvariants(list, one, 1);
    assert(list.getLatest(latest) && latest.recordId == 1);
    assert(std::fabs(list.totalCost() - 500.0) < 1e-9);
    assert(std::fabs(list.totalDowntime() - 2.5) < 1e-9);

    assert(!list.deleteById(999));
    verifyDoublyInvariants(list, one, 1);

    assert(list.deleteById(1));
    verifyDoublyInvariants(list, nullptr, 0);
    assert(!list.getLatest(latest));

    std::cout << "[PASS] Empty and single-record tests\n";
}

void testInsertDeleteAndDuplicates() {
    DoublyLinkedList list;
    ServiceRecord latest;

    // Insert middle baseline: 2026-05-10 (id 1).
    list.insertSorted(makeRecord(1, "M002", 2026, 5, 10, Category::Inspection, 1.0, 100.0));
    { const int exp[] = {1}; verifyDoublyInvariants(list, exp, 1); }

    // Insert at tail: 2026-05-20 (id 2).
    list.insertSorted(makeRecord(2, "M002", 2026, 5, 20, Category::Preventive, 2.0, 200.0));
    { const int exp[] = {1, 2}; verifyDoublyInvariants(list, exp, 2); }

    // Insert at head: 2026-05-01 (id 3).
    list.insertSorted(makeRecord(3, "M002", 2026, 5, 1, Category::Breakdown, 3.0, 300.0));
    { const int exp[] = {3, 1, 2}; verifyDoublyInvariants(list, exp, 3); }

    // Insert in middle: 2026-05-15 (id 4).
    list.insertSorted(makeRecord(4, "M002", 2026, 5, 15, Category::Breakdown, 4.0, 400.0));
    { const int exp[] = {3, 1, 4, 2}; verifyDoublyInvariants(list, exp, 4); }

    // Duplicate dates must stay in insertion order:
    // Same as head (2026-05-01, id 5) -> after id 3.
    list.insertSorted(makeRecord(5, "M002", 2026, 5, 1, Category::Inspection, 0.5, 50.0));
    { const int exp[] = {3, 5, 1, 4, 2}; verifyDoublyInvariants(list, exp, 5); }

    // Same as middle (2026-05-10, id 6) -> after id 1.
    list.insertSorted(makeRecord(6, "M002", 2026, 5, 10, Category::Preventive, 0.5, 50.0));
    { const int exp[] = {3, 5, 1, 6, 4, 2}; verifyDoublyInvariants(list, exp, 6); }

    // Same as tail (2026-05-20, id 7) -> after id 2.
    list.insertSorted(makeRecord(7, "M002", 2026, 5, 20, Category::Breakdown, 1.0, 100.0));
    { const int exp[] = {3, 5, 1, 6, 4, 2, 7}; verifyDoublyInvariants(list, exp, 7); }

    assert(list.getLatest(latest) && latest.recordId == 7);
    assert(std::fabs(list.totalCost() - 1200.0) < 1e-9);
    assert(std::fabs(list.totalDowntime() - 12.0) < 1e-9);

    // Delete middle (id 6).
    assert(list.deleteById(6));
    { const int exp[] = {3, 5, 1, 4, 2, 7}; verifyDoublyInvariants(list, exp, 6); }

    // Delete head (id 3).
    assert(list.deleteById(3));
    { const int exp[] = {5, 1, 4, 2, 7}; verifyDoublyInvariants(list, exp, 5); }

    // Delete tail (id 7).
    assert(list.deleteById(7));
    { const int exp[] = {5, 1, 4, 2}; verifyDoublyInvariants(list, exp, 4); }
    assert(list.getLatest(latest) && latest.recordId == 2);

    // Non-existent delete.
    assert(!list.deleteById(999));
    { const int exp[] = {5, 1, 4, 2}; verifyDoublyInvariants(list, exp, 4); }

    // Clear resets everything.
    list.clear();
    verifyDoublyInvariants(list, nullptr, 0);

    std::cout << "[PASS] Insert, delete, duplicate-date, and invariant tests\n";
}

void testFrequentBreakdowns() {
    // Exactly 90 days apart: 2026-01-01 to 2026-04-01 (non-leap year: 31+28+31 = 90).
    DoublyLinkedList exact90;
    exact90.insertSorted(makeRecord(1, "M010", 2026, 1, 1, Category::Breakdown));
    exact90.insertSorted(makeRecord(2, "M010", 2026, 2, 15, Category::Breakdown));
    exact90.insertSorted(makeRecord(3, "M010", 2026, 4, 1, Category::Breakdown));
    assert(toEpochDays(2026, 4, 1) - toEpochDays(2026, 1, 1) == 90);
    assert(exact90.hasFrequentBreakdowns());

    // Exactly 91 days apart: 2026-01-01 to 2026-04-02 -> does NOT count.
    DoublyLinkedList exact91;
    exact91.insertSorted(makeRecord(1, "M010", 2026, 1, 1, Category::Breakdown));
    exact91.insertSorted(makeRecord(2, "M010", 2026, 2, 15, Category::Breakdown));
    exact91.insertSorted(makeRecord(3, "M010", 2026, 4, 2, Category::Breakdown));
    assert(toEpochDays(2026, 4, 2) - toEpochDays(2026, 1, 1) == 91);
    assert(!exact91.hasFrequentBreakdowns());

    // Non-breakdown records inside the window do NOT count.
    DoublyLinkedList mixed;
    mixed.insertSorted(makeRecord(1, "M011", 2026, 1, 1, Category::Breakdown));
    mixed.insertSorted(makeRecord(2, "M011", 2026, 1, 5, Category::Preventive));
    mixed.insertSorted(makeRecord(3, "M011", 2026, 1, 10, Category::Inspection));
    mixed.insertSorted(makeRecord(4, "M011", 2026, 1, 20, Category::Breakdown));
    assert(!mixed.hasFrequentBreakdowns());

    // Later cluster of 3 within 90 days after an earlier isolated breakdown.
    DoublyLinkedList laterCluster;
    laterCluster.insertSorted(makeRecord(1, "M012", 2025, 1, 1, Category::Breakdown));
    laterCluster.insertSorted(makeRecord(2, "M012", 2026, 3, 1, Category::Preventive));
    laterCluster.insertSorted(makeRecord(3, "M012", 2026, 6, 1, Category::Breakdown));
    laterCluster.insertSorted(makeRecord(4, "M012", 2026, 6, 15, Category::Inspection));
    laterCluster.insertSorted(makeRecord(5, "M012", 2026, 7, 1, Category::Breakdown));
    laterCluster.insertSorted(makeRecord(6, "M012", 2026, 8, 29, Category::Breakdown));
    assert(laterCluster.hasFrequentBreakdowns());

    std::cout << "[PASS] Frequent breakdown tests (including 90-day vs 91-day boundary)\n";
}

void testStress100k() {
    constexpr int N = 100000;
    DoublyLinkedList list;
    const int baseDays = toEpochDays(2020, 1, 1);

    for (int i = 0; i < N; ++i) {
        ServiceRecord r;
        r.recordId = i + 1;
        r.machineId = "M050";
        r.date = "2020-01-01";
        r.dateDays = baseDays + (i / 10);
        r.category = (i % 500 == 0) ? Category::Breakdown : Category::Preventive;
        r.fault = (r.category == Category::Breakdown) ? "Sensor error" : "None";
        r.technician = "Priya";
        r.parts = "None";
        r.downtimeHours = 1.0;
        r.costRupees = 10.0;
        list.append(r);
    }

    assert(list.getSize() == static_cast<size_t>(N));
    assert(std::fabs(list.totalCost() - (N * 10.0)) < 1e-6);
    assert(std::fabs(list.totalDowntime() - (N * 1.0)) < 1e-6);

    // Verify forward & backward traversal counts match N and IDs are exact.
    const DoublyNode* curr = list.getHead();
    int seen = 0;
    while (curr != nullptr) {
        assert(curr->data.recordId == seen + 1);
        ++seen;
        curr = curr->next;
    }
    assert(seen == N);

    curr = list.getTail();
    seen = N;
    while (curr != nullptr) {
        assert(curr->data.recordId == seen);
        --seen;
        curr = curr->prev;
    }
    assert(seen == 0);

    // Delete head, middle, and tail.
    assert(list.deleteById(1));
    assert(list.deleteById(N / 2));
    assert(list.deleteById(N));
    assert(list.getSize() == static_cast<size_t>(N - 3));
    assert(list.getHead()->data.recordId == 2);
    assert(list.getTail()->data.recordId == N - 1);

    std::cout << "[PASS] Stress test with " << N << " records\n";
}

// Verifies head/tail/next link consistency, non-decreasing dateDays,
// and exact forward + backward ID order for SinglyLinkedList.
void verifySinglyInvariants(const SinglyLinkedList& list,
                            const int* expectedIds, size_t expectedCount) {
    assert(list.getSize() == expectedCount);
    assert(list.isEmpty() == (expectedCount == 0));

    if (expectedCount == 0) {
        assert(list.getHead() == nullptr);
        assert(list.getTail() == nullptr);
        return;
    }

    assert(list.getHead() != nullptr);
    assert(list.getTail() != nullptr);
    assert(list.getTail()->next == nullptr);

    // Forward pass.
    const SinglyNode* curr = list.getHead();
    const SinglyNode* prev = nullptr;
    size_t count = 0;
    while (curr != nullptr) {
        if (prev != nullptr) {
            assert(prev->data.dateDays <= curr->data.dateDays);
        }
        assert(count < expectedCount);
        assert(curr->data.recordId == expectedIds[count]);
        prev = curr;
        curr = curr->next;
        ++count;
    }
    assert(count == expectedCount);
    assert(prev == list.getTail());

    // Backward pass via forEachBackward.
    size_t backCount = expectedCount;
    list.forEachBackward([&](const ServiceRecord& r) {
        assert(backCount > 0);
        --backCount;
        assert(r.recordId == expectedIds[backCount]);
    });
    assert(backCount == 0);
}

void testSinglyList() {
    SinglyLinkedList list;
    ServiceRecord latest;

    // Empty list.
    verifySinglyInvariants(list, nullptr, 0);
    assert(!list.getLatest(latest));
    assert(!list.deleteById(1));
    assert(list.totalCost() == 0.0);
    assert(list.totalDowntime() == 0.0);
    assert(!list.hasFrequentBreakdowns());

    // Single record and delete only record.
    list.insertSorted(makeRecord(1, "M001", 2026, 5, 10, Category::Preventive, 2.5, 500.0));
    { const int exp[] = {1}; verifySinglyInvariants(list, exp, 1); }
    assert(list.getLatest(latest) && latest.recordId == 1);
    assert(!list.deleteById(999));
    assert(list.deleteById(1));
    verifySinglyInvariants(list, nullptr, 0);

    // Insert head, middle, tail, and duplicate dates.
    list.insertSorted(makeRecord(1, "M002", 2026, 5, 10, Category::Inspection, 1.0, 100.0));
    list.insertSorted(makeRecord(2, "M002", 2026, 5, 20, Category::Preventive, 2.0, 200.0));
    list.insertSorted(makeRecord(3, "M002", 2026, 5, 1, Category::Breakdown, 3.0, 300.0));
    list.insertSorted(makeRecord(4, "M002", 2026, 5, 15, Category::Breakdown, 4.0, 400.0));
    list.insertSorted(makeRecord(5, "M002", 2026, 5, 1, Category::Inspection, 0.5, 50.0));
    list.insertSorted(makeRecord(6, "M002", 2026, 5, 10, Category::Preventive, 0.5, 50.0));
    list.insertSorted(makeRecord(7, "M002", 2026, 5, 20, Category::Breakdown, 1.0, 100.0));
    { const int exp[] = {3, 5, 1, 6, 4, 2, 7}; verifySinglyInvariants(list, exp, 7); }
    assert(list.getLatest(latest) && latest.recordId == 7);
    assert(std::fabs(list.totalCost() - 1200.0) < 1e-9);
    assert(std::fabs(list.totalDowntime() - 12.0) < 1e-9);

    // Delete middle, head, tail, and non-existent.
    assert(list.deleteById(6));
    { const int exp[] = {3, 5, 1, 4, 2, 7}; verifySinglyInvariants(list, exp, 6); }
    assert(list.deleteById(3));
    { const int exp[] = {5, 1, 4, 2, 7}; verifySinglyInvariants(list, exp, 5); }
    assert(list.deleteById(7));
    { const int exp[] = {5, 1, 4, 2}; verifySinglyInvariants(list, exp, 4); }
    assert(!list.deleteById(999));
    assert(list.getLatest(latest) && latest.recordId == 2);

    // Frequent breakdowns: 90 days counts, 91 days does not.
    SinglyLinkedList exact90;
    exact90.insertSorted(makeRecord(1, "M010", 2026, 1, 1, Category::Breakdown));
    exact90.insertSorted(makeRecord(2, "M010", 2026, 2, 15, Category::Breakdown));
    exact90.insertSorted(makeRecord(3, "M010", 2026, 4, 1, Category::Breakdown));
    assert(exact90.hasFrequentBreakdowns());

    SinglyLinkedList exact91;
    exact91.insertSorted(makeRecord(1, "M010", 2026, 1, 1, Category::Breakdown));
    exact91.insertSorted(makeRecord(2, "M010", 2026, 2, 15, Category::Breakdown));
    exact91.insertSorted(makeRecord(3, "M010", 2026, 4, 2, Category::Breakdown));
    assert(!exact91.hasFrequentBreakdowns());

    // Stress test: 100,000 records.
    constexpr int N = 100000;
    SinglyLinkedList big;
    const int baseDays = toEpochDays(2020, 1, 1);
    for (int i = 0; i < N; ++i) {
        ServiceRecord r;
        r.recordId = i + 1;
        r.machineId = "M050";
        r.date = "2020-01-01";
        r.dateDays = baseDays + (i / 10);
        r.category = (i % 500 == 0) ? Category::Breakdown : Category::Preventive;
        r.fault = (r.category == Category::Breakdown) ? "Sensor error" : "None";
        r.technician = "Priya";
        r.parts = "None";
        r.downtimeHours = 1.0;
        r.costRupees = 10.0;
        big.append(r);
    }
    assert(big.getSize() == static_cast<size_t>(N));
    assert(std::fabs(big.totalCost() - (N * 10.0)) < 1e-6);

    int expectedBack = N;
    big.forEachBackward([&](const ServiceRecord& r) {
        assert(r.recordId == expectedBack);
        --expectedBack;
    });
    assert(expectedBack == 0);

    assert(big.deleteById(1));
    assert(big.deleteById(N / 2));
    assert(big.deleteById(N));
    assert(big.getSize() == static_cast<size_t>(N - 3));
    assert(big.getHead()->data.recordId == 2);
    assert(big.getTail()->data.recordId == N - 1);

    std::cout << "[PASS] Singly linked list tests (including 90/91-day boundary and 100k stress test)\n";
}

void testManagerAndCsv() {
    MaintenanceManager mgr;
    std::string err;
    int id1 = 0, id2 = 0, id3 = 0;

    // Add valid records including a backdated one and a duplicate date.
    assert(mgr.addRecord("M001", "2026-05-10", "Breakdown", "Motor jam",
                         "Arjun", "Bearing; Seal", "4.0", "5000", id1, err));
    assert(mgr.addRecord("M001", "2026-05-01", "Preventive", "None",
                         "Priya", "None", "1.0", "800", id2, err));
    assert(mgr.addRecord("M001", "2026-05-10", "Inspection", "None",
                         "Karthik", "None", "0.5", "300", id3, err));
    assert(id1 == 1 && id2 == 2 && id3 == 3);

    // Invalid adds must fail without crashing.
    int dummy = 0;
    assert(!mgr.addRecord("M101", "2026-05-10", "Preventive", "None",
                          "Arjun", "None", "1", "100", dummy, err));
    assert(!mgr.addRecord("M001", "2026-05-10", "Breakdown", "None",
                          "Arjun", "None", "1", "100", dummy, err));
    assert(!mgr.addRecord("M001", "2026-05-10", "Preventive", "None",
                          "Arjun", "Bearing, Seal", "1", "100", dummy, err));
    assert(!mgr.addRecord("M001", "2026-05-10", "Preventive", "None",
                          "Arjun", "None", "nan", "100", dummy, err));
    assert(!mgr.addRecord("M001", "2026-05-10", "Preventive", "None",
                          "Arjun", "None", "1", "0x20", dummy, err));

    // Latest service should be id3 (same day as id1, inserted after).
    ServiceRecord latest;
    assert(mgr.getLatestService("M001", latest, err));
    assert(latest.recordId == id3);

    // Delete requires matching machine ID AND record ID.
    assert(!mgr.deleteRecord("M002", std::to_string(id2), err));
    assert(mgr.deleteRecord("M001", std::to_string(id2), err));
    assert(!mgr.deleteRecord("M001", std::to_string(id2), err));

    MachineTotals t;
    assert(mgr.getMachineTotals("M001", t, err));
    assert(t.recordCount == 2);
    assert(std::fabs(t.totalDowntime - 4.5) < 1e-9);
    assert(std::fabs(t.totalCost - 5300.0) < 1e-9);

    // Load a temporary CSV containing valid rows and bad rows.
    const std::string badCsvPath = "tests/tmp_mixed.csv";
    {
        std::ofstream out(badCsvPath);
        out << "machine_id,date,category,fault,technician,parts,downtime_hours,cost_rupees\n";
        out << "M002,2026-01-01,Breakdown,Leak,Deepak,O-ring,2,1000\n";
        out << "M002,2026-02-15,Breakdown,Valve,Deepak,Valve,3,2000\n";
        out << "M002,2026-04-01,Breakdown,Seal,Sneha,Seal,4,3000\n";  // 90 days from 01-01
        out << "M003,2026-01-01,Breakdown,BadRowTooFewCols\n";         // wrong column count
        out << "M003,2026-01-01,Breakdown,Extra,A,B,1,2,EXTRA\n";      // wrong column count
        out << "M999,2026-01-01,Preventive,None,A,None,1,100\n";       // unknown machine
        out << "M003,2023-02-29,Preventive,None,A,None,1,100\n";       // impossible leap date
        out << "M003,2026-01-01,Preventive,None,A,None,-1,100\n";      // negative downtime
        out << "M003,2026-01-01,Preventive,None,A,None,1,inf\n";       // inf cost
        out << "M003,2026-01-01,UnknownCat,None,A,None,1,100\n";       // bad category
        out << "M003,2026-01-01,Breakdown,None,A,None,1,100\n";        // None fault on breakdown
    }

    int loaded = 0, skipped = 0;
    std::ostringstream errLog;
    assert(mgr.loadFromCsv(badCsvPath, loaded, skipped, errLog));
    assert(loaded == 3);
    assert(skipped == 8);
    std::remove(badCsvPath.c_str());

    // M002 has 3 breakdowns exactly 90 days apart -> frequent breakdown!
    assert(mgr.getMachineTotals("M002", t, err));
    assert(t.frequentBreakdown);

    MachineTotals factory = mgr.getFactoryTotals();
    assert(factory.recordCount == 5);
    assert(std::fabs(factory.totalCost - 11300.0) < 1e-9);

    // Load the real sample CSV into a fresh manager and check reports write cleanly.
    MaintenanceManager sampleMgr;
    std::ostringstream sampleErr;
    assert(sampleMgr.loadFromCsv("data/sample_records.csv", loaded, skipped, sampleErr));
    assert(loaded == 213);
    assert(skipped == 0);
    for (int i = 0; i < NUM_MACHINES; ++i) {
        std::string mid = MaintenanceManager::indexToMachineId(i);
        assert(sampleMgr.getMachineTotals(mid, t, err) && t.recordCount > 0);
    }
    assert(sampleMgr.getMachineTotals("M002", t, err) && t.frequentBreakdown);
    assert(sampleMgr.getMachineTotals("M003", t, err) && !t.frequentBreakdown);
    assert(sampleMgr.getMachineTotals("M010", t, err) && t.frequentBreakdown);
    assert(sampleMgr.getMachineTotals("M025", t, err) && t.frequentBreakdown);
    assert(sampleMgr.getMachineTotals("M050", t, err) && t.frequentBreakdown);
    assert(sampleMgr.getMachineTotals("M075", t, err) && t.frequentBreakdown);

    assert(sampleMgr.writeMaintenanceHistoryReport("reports/maintenance_history.txt", err));
    assert(sampleMgr.writeCostReport("reports/cost_report.txt", err));

    std::cout << "[PASS] Manager, CSV bad-row handling, sample CSV, and report tests\n";
}

}  // namespace

int main() {
    testValidation();
    testEmptyAndSingleRecord();
    testInsertDeleteAndDuplicates();
    testFrequentBreakdowns();
    testStress100k();
    testSinglyList();
    testManagerAndCsv();
    std::cout << "All tests passed.\n";
    return 0;
}
