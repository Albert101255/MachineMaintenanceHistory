#include "doubly_list.hpp"

DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

void DoublyLinkedList::clear() {
    DoublyNode* curr = head_;
    while (curr != nullptr) {
        DoublyNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

void DoublyLinkedList::append(const ServiceRecord& record) {
    DoublyNode* node = new DoublyNode(record);
    if (tail_ == nullptr) {
        head_ = node;
        tail_ = node;
    } else {
        node->prev = tail_;
        tail_->next = node;
        tail_ = node;
    }
    ++size_;
}

void DoublyLinkedList::insertSorted(const ServiceRecord& record) {
    DoublyNode* node = new DoublyNode(record);

    // Case 1: Empty list.
    if (head_ == nullptr) {
        head_ = node;
        tail_ = node;
        size_ = 1;
        return;
    }

    // Search backward from tail. Stop at the first node with dateDays <= record.dateDays
    // so equal dates remain in insertion order.
    DoublyNode* curr = tail_;
    while (curr != nullptr && curr->data.dateDays > record.dateDays) {
        curr = curr->prev;
    }

    if (curr == nullptr) {
        // Case 2: New node is strictly earlier than head.
        node->next = head_;
        head_->prev = node;
        head_ = node;
    } else if (curr == tail_) {
        // Case 3: New node is on or after tail (most common case).
        node->prev = tail_;
        tail_->next = node;
        tail_ = node;
    } else {
        // Case 4: Insert right after curr in the middle.
        node->prev = curr;
        node->next = curr->next;
        curr->next->prev = node;
        curr->next = node;
    }
    ++size_;
}

bool DoublyLinkedList::deleteById(int recordId) {
    DoublyNode* curr = head_;
    while (curr != nullptr && curr->data.recordId != recordId) {
        curr = curr->next;
    }
    if (curr == nullptr) {
        return false;
    }

    if (curr->prev != nullptr) {
        curr->prev->next = curr->next;
    } else {
        head_ = curr->next;
    }

    if (curr->next != nullptr) {
        curr->next->prev = curr->prev;
    } else {
        tail_ = curr->prev;
    }

    delete curr;
    --size_;
    return true;
}

bool DoublyLinkedList::getLatest(ServiceRecord& out) const {
    if (tail_ == nullptr) {
        return false;
    }
    out = tail_->data;
    return true;
}

double DoublyLinkedList::totalCost() const {
    double sum = 0.0;
    const DoublyNode* curr = head_;
    while (curr != nullptr) {
        sum += curr->data.costRupees;
        curr = curr->next;
    }
    return sum;
}

double DoublyLinkedList::totalDowntime() const {
    double sum = 0.0;
    const DoublyNode* curr = head_;
    while (curr != nullptr) {
        sum += curr->data.downtimeHours;
        curr = curr->next;
    }
    return sum;
}

bool DoublyLinkedList::hasFrequentBreakdowns(int minCount, int windowDays) const {
    if (minCount <= 0) {
        return true;
    }

    const DoublyNode* left = head_;
    int breakdownCount = 0;

    for (const DoublyNode* right = head_; right != nullptr; right = right->next) {
        if (right->data.category != Category::Breakdown) {
            continue;
        }
        ++breakdownCount;

        // Shrink the window from the left until all counted breakdowns lie within windowDays.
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
