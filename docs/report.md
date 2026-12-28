# Technical Report — Q12: Machine Maintenance History

## 1. Requirements

A factory maintains chronological maintenance records for **100 machines** (`M001` to `M100`). Each record stores:

- Unique `recordId` (assigned automatically)
- `machineId` (`M001`–`M100`)
- `date` (`YYYY-MM-DD`) and `dateDays` (days since `1970-01-01`, used for all comparisons)
- `category` (`Breakdown`, `Preventive`, or `Inspection`)
- `fault`, `technician`, `parts` (`;` separates multiple parts; no commas allowed; `"None"` allowed for `parts`, and for `fault` on `Preventive`/`Inspection`)
- `downtimeHours` (non-negative, in hours)
- `costRupees` (non-negative, in rupees)

Functional requirements:
1. Add records (including backdated historical records placed in correct date order, keeping equal dates in insertion order)
2. Navigate a machine's history forward and backward (`Next`, `Previous`, `Latest`, `Quit`)
3. Retrieve the latest service record
4. Delete erroneous records unambiguously using `machineId` and `recordId`
5. Calculate total downtime and cost (per machine and factory-wide)
6. Identify frequent breakdowns (`>= 3` `Breakdown` records within any `90`-day window; both are named constants)
7. Load records from CSV while rejecting malformed rows cleanly
8. Generate a maintenance history report and a cost report

Constraints:
- Hand-written doubly and singly linked lists (no `std::list`, `std::forward_list`, `std::vector`, or `std::map` for record storage)
- No memory leaks (iterative destructors, copying disabled with `= delete`)
- Compiled cleanly with `-std=c++17 -Wall -Wextra -Wpedantic -O2`

---

## 2. Data Structure Choice and Justification

The system uses a **fixed array of 100 doubly linked lists** (`DoublyLinkedList machines_[NUM_MACHINES]`), each storing `head_`, `tail_`, and `size_`.

- **Direct machine lookup**: `M001`–`M100` map to array indices `0`–`99` in **O(1)** time.
- **Unbounded per-machine history**: One machine can have 1 record while another has 100,000 without wasting contiguous array space or resizing.
- **Bidirectional navigation**: Each `DoublyNode` stores `prev` and `next`, so interactive navigation (`Next` / `Previous`) and backward traversal run in **O(1)** per step and **O(1)** extra memory.
- **Recent backdated inserts**: In real maintenance logs, missed entries are usually recent. Searching backward from `tail_` finds the insertion point near the end quickly.
- **Instant latest service**: Keeping `tail_` on a date-sorted list makes latest-record lookup **O(1)**.
- **Comparison structure**: `SinglyLinkedList` implements the same operations using only `next` (plus `head_`, `tail_`, `size_`). Its backward traversal uses a temporary heap array of node pointers to avoid stack overflow at 100,000 nodes.

Date comparison stores only **`dateDays`** (calculated via Howard Hinnant's civil-to-days formula), so chronological ordering and 90-day window checks are simple integer comparisons and subtractions.

---

## 3. Pseudocode

### Doubly Linked List — `insertSorted` (backward search from `tail`)
```text
node = new DoublyNode(record)
IF head == NULL:
    head = tail = node
    size = 1
    RETURN

curr = tail
WHILE curr != NULL AND curr.data.dateDays > record.dateDays:
    curr = curr.prev

IF curr == NULL:                 // strictly earlier than head
    node.next = head
    head.prev = node
    head = node
ELSE IF curr == tail:            // on or after tail (preserves insertion order)
    node.prev = tail
    tail.next = node
    tail = node
ELSE:                            // middle insert right after curr
    node.prev = curr
    node.next = curr.next
    curr.next.prev = node
    curr.next = node
size = size + 1
```

### Singly Linked List — `insertSorted` (tail fast path + forward search)
```text
node = new SinglyNode(record)
IF head == NULL:
    head = tail = node
    size = 1
    RETURN
IF record.dateDays >= tail.data.dateDays:
    tail.next = node
    tail = node
    size = size + 1
    RETURN
IF record.dateDays < head.data.dateDays:
    node.next = head
    head = node
    size = size + 1
    RETURN

curr = head
WHILE curr.next != NULL AND curr.next.data.dateDays <= record.dateDays:
    curr = curr.next
node.next = curr.next
curr.next = node
size = size + 1
```

### Delete by `(machineId, recordId)`
```text
Find machineIndex from machineId (O(1))
Search machine's list for recordId:
    DLL: unlink curr using curr.prev and curr.next; update head/tail; delete curr
    SLL: track trailing prev pointer; unlink curr; update head/tail; delete curr
size = size - 1
```

### Frequent Breakdowns (Two-Pointer Sliding Window)
```text
left = head
breakdownCount = 0
FOR right = head; right != NULL; right = right.next:
    IF right.data.category != Breakdown: CONTINUE
    breakdownCount = breakdownCount + 1
    WHILE left != NULL AND (
          left.data.category != Breakdown
          OR (right.data.dateDays - left.data.dateDays) > 90):
        IF left.data.category == Breakdown:
            breakdownCount = breakdownCount - 1
        left = left.next
    IF breakdownCount >= 3:
        RETURN true
RETURN false
```
*(Using `> 90` means two breakdowns exactly 90 days apart count in the same window; 91 days apart do not.)*

---

## 4. Time and Space Complexity

| Operation | Doubly Linked List | Singly Linked List |
|---|---|---|
| Machine lookup (`M001`–`M100`) | O(1) via array index | O(1) via array index |
| Append (latest date) | O(1) | O(1) |
| Chronological insert (backdated) | O(n) worst-case; fast near `tail` | O(n) worst-case; fast near `head` |
| Delete by `(machineId, recordId)` | O(n) search, O(1) unlink | O(n) search, O(1) unlink with `prev` |
| Latest service lookup (`tail`) | O(1) | O(1) |
| Forward traversal | O(n) time, O(1) extra space | O(n) time, O(1) extra space |
| Backward traversal | O(n) time, **O(1)** extra space | O(n) time, **O(n)** extra space |
| Frequent breakdown check | O(n) time, O(1) extra space | O(n) time, O(1) extra space |
| Cost & downtime totals | O(n) per machine, O(total) factory | O(n) per machine, O(total) factory |
| Node memory (`sizeof`) | **208 bytes/node** | **200 bytes/node** |

---

## 5. Test Results

All tests live in `tests/test_main.cpp` using `<cassert>` only and cover:
- Input validation (machine IDs, leap years including 1900/2000/2023/2024, impossible dates, future dates, categories, empty/comma text fields, `"None"` rules, negative/`nan`/`inf`/`0x10`/`1e5`/`"."`/400-digit numbers, positive integers)
- Empty list and single-record operations
- Insert at head, middle, and tail
- Duplicate dates preserving insertion order
- Delete head, middle, tail, non-existent ID, and only record
- Forward and backward pointer invariants after every change
- Frequent breakdowns: exact **90-day** span (counts) and **91-day** span (does not count), non-breakdowns ignored, multiple clusters
- `SinglyLinkedList` parity suite (same edge cases + `forEachBackward`)
- `MaintenanceManager`, CSV bad-row skipping (wrong column counts and invalid values), `data/sample_records.csv` (213 loaded, 0 skipped across all 100 machines), and report generation
- Stress test with **100,000 records** on both lists

Actual `make test` output:
```text
[PASS] Validation tests
[PASS] Empty and single-record tests
[PASS] Insert, delete, duplicate-date, and invariant tests
[PASS] Frequent breakdown tests (including 90-day vs 91-day boundary)
[PASS] Stress test with 100000 records
[PASS] Singly linked list tests (including 90/91-day boundary and 100k stress test)
[PASS] Manager, CSV bad-row handling, sample CSV, and report tests
All tests passed.
```

---

## 6. Benchmark Results and Analysis

Measured with `bench/bench_main.cpp` using `std::chrono::steady_clock`, fixed seed `42`, compiled with `-std=c++17 -O2`, reporting the **median of 5 runs** (ms). Same random inputs were given to both lists.

- `sizeof(DoublyNode) = 208 bytes`
- `sizeof(SinglyNode) = 200 bytes`

> **Memory note:** All memory figures below are `sizeof(node) * N` only, **excluding any heap allocations made by `std::string` fields** (e.g., for longer strings beyond Small String Optimization).

### N = 1,000 records
| Operation | Doubly (ms) | Singly (ms) |
|---|---:|---:|
| Append (N records) | 0.0969 | 0.0897 |
| Insert recent backdated (200×) | 0.0444 | 1.0009 |
| Insert old backdated (200×) | 1.0725 | 0.0488 |
| Delete by record ID (200×) | 0.4435 | 0.4464 |
| Latest lookup (100,000×) | 4.4210 | 4.2387 |
| Forward traversal (N) | 0.0315 | 0.0288 |
| Backward traversal (N) | 0.0093 | 0.0102 |

Memory (`sizeof(node)` only, excluding `std::string` heap): Doubly = `208,000` bytes (`203.1250 KiB`), Singly = `200,000` bytes (`195.3125 KiB`). Temp array for Singly backward traversal: `8,000` bytes (`7.8125 KiB`).

### N = 10,000 records
| Operation | Doubly (ms) | Singly (ms) |
|---|---:|---:|
| Append (N records) | 1.9907 | 1.8477 |
| Insert recent backdated (200×) | 0.3067 | 60.0704 |
| Insert old backdated (200×) | 71.7831 | 0.4188 |
| Delete by record ID (200×) | 34.2162 | 25.9981 |
| Latest lookup (100,000×) | 7.2919 | 7.3647 |
| Forward traversal (N) | 0.6223 | 0.4839 |
| Backward traversal (N) | 0.3073 | 0.6955 |

Memory (`sizeof(node)` only, excluding `std::string` heap): Doubly = `2,080,000` bytes (`2031.2500 KiB`), Singly = `2,000,000` bytes (`1953.1250 KiB`). Temp array for Singly backward traversal: `80,000` bytes (`78.1250 KiB`).

### N = 100,000 records
| Operation | Doubly (ms) | Singly (ms) |
|---|---:|---:|
| Append (N records) | 12.3182 | 13.3060 |
| Insert recent backdated (200×) | 4.0930 | 553.5635 |
| Insert old backdated (200×) | 573.6194 | 3.8890 |
| Delete by record ID (200×) | 343.3033 | 333.4321 |
| Latest lookup (100,000×) | 6.5660 | 5.7806 |
| Forward traversal (N) | 3.2120 | 4.2876 |
| Backward traversal (N) | 2.5726 | 4.8184 |

Memory (`sizeof(node)` only, excluding `std::string` heap): Doubly = `20,800,000` bytes (`20312.5000 KiB`), Singly = `20,000,000` bytes (`19531.2500 KiB`). Temp array for Singly backward traversal: `800,000` bytes (`781.2500 KiB`).

### Analysis
- **Recent backdated inserts (newest 5%)**: At `N = 100,000`, Doubly is **~135× faster** (`4.0930 ms` vs `553.5635 ms`) because searching backward from `tail_` finds the slot almost immediately.
- **Old backdated inserts (oldest 5%)**: At `N = 100,000`, Singly is **~147× faster** (`3.8890 ms` vs `573.6194 ms`) because it searches forward from `head_`.
- **Backward traversal**: At `N = 100,000`, Doubly is **~1.9× faster** (`2.5726 ms` vs `4.8184 ms`) and uses **0 bytes** of extra memory, while Singly allocates and frees `781.25 KiB`.
- **Where Doubly has no advantage**: Append, delete by record ID, latest lookup, and forward traversal perform comparably on both lists, and Doubly pays **+8 bytes per node** (~4% extra node memory, excluding `std::string` heap) for the `prev` pointer.
- **Constant-time latest lookup**: `100,000` calls to `getLatest()` stay within `~4.2–7.4 ms` across all three sizes, confirming **O(1)** behavior.

---

## 7. Limitations

1. **No persistence across runs**: Records live in memory and must be re-imported from CSV after exiting.
2. **Linear delete by ID**: Deleting by `recordId` scans one machine's list in **O(n)** time. Adding a secondary index (hash table mapping `recordId → Node*`) would make delete **O(1)**.
3. **Fixed machine count**: `NUM_MACHINES = 100` (`M001`–`M100`) is fixed at compile time.
4. **No quoted CSV fields**: Commas are disallowed in text fields; `;` is used for multiple parts.
5. **Linear total recomputation**: Cost and downtime totals traverse the list rather than maintaining cached running sums.

---

## 8. Industrial Relevance

Real Computerized Maintenance Management Systems (CMMS) in manufacturing plants track asset histories in chronological order to:
- Spot **chronic failure machines** early (the 3-in-90-days rule is a practical trigger for root-cause analysis or overhaul).
- Support **audit trails** when late paper job cards are entered with backdated service dates.
- Track **downtime hours and spare-parts spend** per machine for preventive-vs-corrective budgeting.
- Let technicians step **backward and forward** from the most recent repair to diagnose recurring faults quickly.
