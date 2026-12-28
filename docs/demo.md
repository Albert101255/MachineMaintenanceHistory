# Console Demonstration — Q12: Machine Maintenance History

Real captured session from `./maintenance_app` demonstrating all 7 functional requirements:
1. Load sample CSV covering all 100 machines (`M001`–`M100`) and add a new record
2. Navigate a machine's history forward and backward (including boundary message)
3. Retrieve the latest service record
4. Insert a historical (backdated) record in correct chronological order
5. Delete an erroneous record by Machine ID and Record ID
6. Calculate total cost and downtime (per machine and factory-wide)
7. Identify frequent breakdown machines (`>= 3` Breakdowns in `<= 90` days) and generate reports

```text

=== Machine Maintenance History (Q12) ===
1. Add service record (supports backdated dates)
2. Navigate machine history (Next / Prev / Latest / Quit)
3. View latest service for a machine
4. Delete a record (by Machine ID and Record ID)
5. Show machine cost and downtime totals
6. Show factory-wide totals
7. Show frequent breakdown machines
8. Load records from CSV file
9. Generate history and cost reports
10. Exit
Select option (1-10): CSV path [data/sample_records.csv]: CSV load complete: 213 loaded, 0 skipped.

=== Machine Maintenance History (Q12) ===
1. Add service record (supports backdated dates)
2. Navigate machine history (Next / Prev / Latest / Quit)
3. View latest service for a machine
4. Delete a record (by Machine ID and Record ID)
5. Show machine cost and downtime totals
6. Show factory-wide totals
7. Show frequent breakdown machines
8. Load records from CSV file
9. Generate history and cost reports
10. Exit
Select option (1-10): Machine ID (M001-M100): Date (YYYY-MM-DD): Category (Breakdown/Preventive/Inspection): Fault (None allowed for Preventive/Inspection): Technician: Parts (use ';' to separate, or None): Downtime (hours): Cost (Rs.): Record added successfully with ID #214.

=== Machine Maintenance History (Q12) ===
1. Add service record (supports backdated dates)
2. Navigate machine history (Next / Prev / Latest / Quit)
3. View latest service for a machine
4. Delete a record (by Machine ID and Record ID)
5. Show machine cost and downtime totals
6. Show factory-wide totals
7. Show frequent breakdown machines
8. Load records from CSV file
9. Generate history and cost reports
10. Exit
Select option (1-10): Machine ID (M001-M100): Date (YYYY-MM-DD): Category (Breakdown/Preventive/Inspection): Fault (None allowed for Preventive/Inspection): Technician: Parts (use ';' to separate, or None): Downtime (hours): Cost (Rs.): Record added successfully with ID #215.

=== Machine Maintenance History (Q12) ===
1. Add service record (supports backdated dates)
2. Navigate machine history (Next / Prev / Latest / Quit)
3. View latest service for a machine
4. Delete a record (by Machine ID and Record ID)
5. Show machine cost and downtime totals
6. Show factory-wide totals
7. Show frequent breakdown machines
8. Load records from CSV file
9. Generate history and cost reports
10. Exit
Select option (1-10): Machine ID (M001-M100): 
Showing latest record:
  [ID #214] M001 | 2026-12-01 | Preventive | Fault: None | Tech: Arjun Nair | Parts: Oil filter | Downtime: 1.00 hrs | Cost: Rs. 1500.00
[N]ext, [P]revious, [L]atest, [Q]uit: Already at the newest (end) record.
[N]ext, [P]revious, [L]atest, [Q]uit:   [ID #5] M001 | 2026-05-05 | Breakdown | Fault: Motor overheating | Tech: Priya Menon | Parts: Cooling fan; Thermal paste | Downtime: 5.00 hrs | Cost: Rs. 7800.00
[N]ext, [P]revious, [L]atest, [Q]uit:   [ID #4] M001 | 2026-03-20 | Breakdown | Fault: Belt snapped | Tech: Arjun Nair | Parts: V-belt | Downtime: 3.50 hrs | Cost: Rs. 3200.00
[N]ext, [P]revious, [L]atest, [Q]uit: Latest record:
  [ID #214] M001 | 2026-12-01 | Preventive | Fault: None | Tech: Arjun Nair | Parts: Oil filter | Downtime: 1.00 hrs | Cost: Rs. 1500.00
[N]ext, [P]revious, [L]atest, [Q]uit: 
=== Machine Maintenance History (Q12) ===
1. Add service record (supports backdated dates)
2. Navigate machine history (Next / Prev / Latest / Quit)
3. View latest service for a machine
4. Delete a record (by Machine ID and Record ID)
5. Show machine cost and downtime totals
6. Show factory-wide totals
7. Show frequent breakdown machines
8. Load records from CSV file
9. Generate history and cost reports
10. Exit
Select option (1-10): Machine ID (M001-M100): Latest service:
  [ID #214] M001 | 2026-12-01 | Preventive | Fault: None | Tech: Arjun Nair | Parts: Oil filter | Downtime: 1.00 hrs | Cost: Rs. 1500.00

=== Machine Maintenance History (Q12) ===
1. Add service record (supports backdated dates)
2. Navigate machine history (Next / Prev / Latest / Quit)
3. View latest service for a machine
4. Delete a record (by Machine ID and Record ID)
5. Show machine cost and downtime totals
6. Show factory-wide totals
7. Show frequent breakdown machines
8. Load records from CSV file
9. Generate history and cost reports
10. Exit
Select option (1-10): Machine ID (M001-M100): Record ID to delete: Record deleted successfully.

=== Machine Maintenance History (Q12) ===
1. Add service record (supports backdated dates)
2. Navigate machine history (Next / Prev / Latest / Quit)
3. View latest service for a machine
4. Delete a record (by Machine ID and Record ID)
5. Show machine cost and downtime totals
6. Show factory-wide totals
7. Show frequent breakdown machines
8. Load records from CSV file
9. Generate history and cost reports
10. Exit
Select option (1-10): Machine ID (M001-M100): Records: 7 | Total Downtime: 18.00 hrs | Total Cost: Rs. 24500.00 | Frequent Breakdowns: YES

=== Machine Maintenance History (Q12) ===
1. Add service record (supports backdated dates)
2. Navigate machine history (Next / Prev / Latest / Quit)
3. View latest service for a machine
4. Delete a record (by Machine ID and Record ID)
5. Show machine cost and downtime totals
6. Show factory-wide totals
7. Show frequent breakdown machines
8. Load records from CSV file
9. Generate history and cost reports
10. Exit
Select option (1-10): Factory Totals -> Records: 214 | Downtime: 380.75 hrs | Cost: Rs. 572400.00

=== Machine Maintenance History (Q12) ===
1. Add service record (supports backdated dates)
2. Navigate machine history (Next / Prev / Latest / Quit)
3. View latest service for a machine
4. Delete a record (by Machine ID and Record ID)
5. Show machine cost and downtime totals
6. Show factory-wide totals
7. Show frequent breakdown machines
8. Load records from CSV file
9. Generate history and cost reports
10. Exit
Select option (1-10): Machines with >= 3 Breakdown records within 90 days:
  M001 (7 total records, Rs. 24500.00)
  M002 (3 total records, Rs. 16600.00)
  M010 (3 total records, Rs. 9250.00)
  M025 (4 total records, Rs. 15300.00)
  M050 (4 total records, Rs. 17650.00)
  M075 (4 total records, Rs. 18200.00)

=== Machine Maintenance History (Q12) ===
1. Add service record (supports backdated dates)
2. Navigate machine history (Next / Prev / Latest / Quit)
3. View latest service for a machine
4. Delete a record (by Machine ID and Record ID)
5. Show machine cost and downtime totals
6. Show factory-wide totals
7. Show frequent breakdown machines
8. Load records from CSV file
9. Generate history and cost reports
10. Exit
Select option (1-10): Reports written to reports/maintenance_history.txt and reports/cost_report.txt

=== Machine Maintenance History (Q12) ===
1. Add service record (supports backdated dates)
2. Navigate machine history (Next / Prev / Latest / Quit)
3. View latest service for a machine
4. Delete a record (by Machine ID and Record ID)
5. Show machine cost and downtime totals
6. Show factory-wide totals
7. Show frequent breakdown machines
8. Load records from CSV file
9. Generate history and cost reports
10. Exit
Select option (1-10): Goodbye.
```
