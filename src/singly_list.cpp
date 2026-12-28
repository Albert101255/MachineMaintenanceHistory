#include "singly_list.hpp"

SinglyLinkedList::~SinglyLinkedList() {
    clear();
}

void SinglyLinkedList::clear() {
    SinglyNode* curr = head_;
    while (curr != nullptr) {
        SinglyNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

void SinglyLinkedList::append(const ServiceRecord& record) {
    SinglyNode* node = new SinglyNode(record);
    if (tail_ == nullptr) {
        head_ = node;
        tail_ = node;
    } else {
        tail_->next = node;
        tail_ = node;
    }
    ++size_;
}

void SinglyLinkedList::insertSorted(const ServiceRecord& record) {
    SinglyNode* node = new SinglyNode(record);

    // Case 1: Empty list.
    if (head_ == nullptr) {
        head_ = node;
        tail_ = node;
        size_ = 1;
        return;
    }

    // Case 2: Fast path for newest or same-as-tail date (preserves insertion order).
    if (record.dateDays >= tail_->data.dateDays) {
        tail_->next = node;
        tail_ = node;
        ++size_;
        return;
    }

    // Case 3: Strictly earlier than head.
    if (record.dateDays < head_->data.dateDays) {
        node->next = head_;
        head_ = node;
        ++size_;
        return;
    }

    // Case 4: Middle insert — advance past all nodes with dateDays <= new dateDays.
    SinglyNode* curr = head_;
    while (curr->next != nullptr && curr->next->data.dateDays <= record.dateDays) {
        curr = curr->next;
    }

    node->next = curr->next;
    curr->next = node;
    ++size_;
}

bool SinglyLinkedList::deleteById(int recordId) {
    SinglyNode* prev = nullptr;
    SinglyNode* curr = head_;

    while (curr != nullptr && curr->data.recordId != recordId) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) {
        return false;
    }

    if (prev == nullptr) {
        head_ = curr->next;
    } else {
        prev->next = curr->next;
    }

    if (curr == tail_) {
        tail_ = prev;
    }

    delete curr;
    --size_;
    return true;
}

bool SinglyLinkedList::getLatest(ServiceRecord& out) const {
    if (tail_ == nullptr) {
        return false;
    }
    out = tail_->data;
    return true;
}

double SinglyLinkedList::totalCost() const {
    double sum = 0.0;
    const SinglyNode* curr = head_;
    while (curr != nullptr) {
        sum += curr->data.costRupees;
        curr = curr->next;
    }
    return sum;
}

double SinglyLinkedList::totalDowntime() const {
    double sum = 0.0;
    const SinglyNode* curr = head_;
    while (curr != nullptr) {
        sum += curr->data.downtimeHours;
        curr = curr->next;
    }
    return sum;
}

bool SinglyLinkedList::hasFrequentBreakdowns(int minCount, int windowDays) const {
    if (minCount <= 0) {
        return true;
    }

    const SinglyNode* left = head_;
    int breakdownCount = 0;

    for (const SinglyNode* right = head_; right != nullptr; right = right->next) {
        if (right->data.category != Category::Breakdown) {
            continue;
        }
        ++breakdownCount;

        while (left != nullptr &&
               (left->data.category != Category::Breakdown ||
                (right->data.dateDays - left->data.dateDays) > windowDays)) {
            if (left->data.category == Category::Breakdown) {
                --breakdownCount;
            }
            left = left->next;
        }

        if (breakdownCount >= minCount) {
            return true;
        }
    }

    return false;
}
