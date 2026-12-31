# Machine Maintenance History (Q12)

- **Student Name:** Abraham Albert R
- **Register Number:** 310625104601
- **Section:** C

A C++17 console application for tracking chronological maintenance records across **100 factory machines** (`M001` to `M100`) using hand-written **doubly linked lists** and a comparison **singly linked list** (no `std::list`, `std::forward_list`, `std::vector`, or `std::map` for record storage).

## Features

- Add maintenance records (including backdated historical records inserted in chronological order; duplicate dates keep insertion order)
- Interactive per-machine history navigation (`Next`, `Previous`, `Latest`, `Quit` with clear boundary messages)
- O(1) latest service lookup (`tail`)
- Unambiguous deletion by **Machine ID** and unique **Record ID**
- Per-machine and factory-wide cost (Rs.) and downtime (hours) totals
- Frequent breakdown detection (`>= 3` `Breakdown` records within any `90`-day window; both thresholds are named constants)
- CSV import with strict column-count checking and per-row validation (bad rows are reported and skipped without crashing)
- Maintenance history report (`reports/maintenance_history.txt`) and cost report (`reports/cost_report.txt`)
- Side-by-side benchmarks comparing `DoublyLinkedList` and `SinglyLinkedList` at 1,000, 10,000, and 100,000 records

## Project Structure

```text
include/   Headers (record, validation, doubly_list, singly_list, manager)
src/       Implementations and console menu (main.cpp)
tests/     Unit and stress tests using <cassert> (no external libraries)
bench/     Benchmark suite using <chrono>
data/      Sample CSV (sample_records.csv)
reports/   Generated output reports (git-ignored)
docs/      Technical report (report.md)
Makefile   Targets: build, test, bench, clean
```

## Build, Test, Run, and Benchmark

Requires `g++` with C++17 support and `make`.

```bash
make build          # Compiles ./maintenance_app (-Wall -Wextra -Wpedantic -O2)
./maintenance_app   # Runs the interactive console menu
make test           # Compiles and runs all unit and 100k stress tests
make bench          # Compiles and runs Doubly vs Singly benchmarks
make clean          # Removes object files and binaries
```

## CSV Format

Exactly **8 comma-separated columns** (optional header row):

```text
machine_id,date,category,fault,technician,parts,downtime_hours,cost_rupees
```

- `machine_id`: `M001` to `M100`
- `date`: `YYYY-MM-DD` (valid calendar date including leap years, no future dates)
- `category`: `Breakdown`, `Preventive`, or `Inspection`
- `fault`: non-empty, no commas (`None` allowed for `Preventive` and `Inspection`, rejected for `Breakdown`)
- `technician`: non-empty, no commas
- `parts`: non-empty, no commas; separate multiple parts with `;` (`None` allowed)
- `downtime_hours`: non-negative finite decimal (`nan`, `inf`, hex like `0x10`, and scientific notation rejected)
- `cost_rupees`: non-negative finite decimal (same strict checks)

Rows with the wrong number of columns or any invalid field are rejected and skipped with a clear line-numbered message.

## Named Constants

Defined in `include/record.hpp`:

- `NUM_MACHINES = 100`
- `FREQUENT_BREAKDOWN_MIN_COUNT = 3`
- `FREQUENT_BREAKDOWN_WINDOW_DAYS = 90`

## Documentation

See [docs/report.md](docs/report.md) for the full design rationale, pseudocode, complexity analysis, test results, real benchmark measurements, comparison graph (`docs/benchmark_graph.png`), limitations, and industrial relevance. Benchmark CSV is saved at [reports/benchmark_results.csv](reports/benchmark_results.csv).

**Latest Benchmark Highlights (`N = 100,000`, median of 5 runs):**
- Recent backdated insert (200x): Doubly `2.9637 ms` vs Singly `401.6925 ms` (**~135.5x faster**)
- Old backdated insert (200x): Singly `3.1406 ms` vs Doubly `435.7555 ms` (**~138.7x faster**)
- Backward traversal (N): Doubly `2.2504 ms` (`0 B` extra) vs Singly `4.7368 ms` (**~2.1x faster**, saves `781.25 KiB` temp buffer)
