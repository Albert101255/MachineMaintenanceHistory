#ifndef SINGLY_LIST_HPP
#define SINGLY_LIST_HPP

#include "record.hpp"

#include <cstddef>

struct SinglyNode {
    ServiceRecord data;
    SinglyNode* next;

    explicit SinglyNode(const ServiceRecord& record)
        : data(record), next(nullptr) {}
};

class SinglyLinkedList {
public:
    SinglyLinkedList() = default;
    ~SinglyLinkedList();

    // Disable copying to prevent shallow copies and double-frees.
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    // Inserts in ascending dateDays order, preserving insertion order for equal dates.
    // Fast-paths append at tail; otherwise searches forward from head.
    void insertSorted(const ServiceRecord& record);

    // Appends directly at tail in O(1) (for already-sorted input).
    void append(const ServiceRecord& record);

    // Deletes the node with the given unique recordId. Returns false if not found.
    bool deleteById(int recordId);

    // Copies the latest (tail) record into out. Returns false if empty.
    bool getLatest(ServiceRecord& out) const;

    // Read-only access for traversal.
    const SinglyNode* getHead() const { return head_; }
    const SinglyNode* getTail() const { return tail_; }

    // Visits records from tail to head using a temporary array of node pointers
    // (avoids std::vector and avoids recursion stack overflow on large lists).
    template <typename Fn>
    void forEachBackward(Fn visit) const {
        if (size_ == 0) {
            return;
        }
        const SinglyNode** nodes = new const SinglyNode*[size_];
        size_t i = 0;
        const SinglyNode* curr = head_;
        while (curr != nullptr) {
            nodes[i] = curr;
            ++i;
            curr = curr->next;
        }
        while (i > 0) {
            --i;
            visit(nodes[i]->data);
        }
        delete[] nodes;
    }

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
    SinglyNode* head_ = nullptr;
    SinglyNode* tail_ = nullptr;
    size_t size_ = 0;
};

#endif
