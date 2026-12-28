#ifndef DOUBLY_LIST_HPP
#define DOUBLY_LIST_HPP

#include "record.hpp"

#include <cstddef>

struct DoublyNode {
    ServiceRecord data;
    DoublyNode* prev;
    DoublyNode* next;

    explicit DoublyNode(const ServiceRecord& record)
        : data(record), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
public:
    DoublyLinkedList() = default;
    ~DoublyLinkedList();

    // Disable copying to prevent shallow copies and double-frees.
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    // Inserts in ascending dateDays order, searching backward from tail.
    // Equal dates keep their insertion order.
    void insertSorted(const ServiceRecord& record);

    // Appends directly at tail in O(1) (for already-sorted input).
    void append(const ServiceRecord& record);

    // Deletes the node with the given unique recordId. Returns false if not found.
    bool deleteById(int recordId);

    // Copies the latest (tail) record into out. Returns false if empty.
    bool getLatest(ServiceRecord& out) const;

    // Read-only access for traversal and interactive navigation.
    const DoublyNode* getHead() const { return head_; }
    const DoublyNode* getTail() const { return tail_; }

    size_t getSize() const { return size_; }
    bool isEmpty() const { return size_ == 0; }

    double totalCost() const;
    double totalDowntime() const;

    // Returns true if there are >= minCount Breakdown records within any windowDays span.
    bool hasFrequentBreakdowns(
        int minCount = FREQUENT_BREAKDOWN_MIN_COUNT,
        int windowDays = FREQUENT_BREAKDOWN_WINDOW_DAYS) const;

    void clear();

private:
    DoublyNode* head_ = nullptr;
    DoublyNode* tail_ = nullptr;
    size_t size_ = 0;
};

#endif
