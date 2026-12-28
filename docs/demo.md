# Console Demonstration — Q12: Machine Maintenance History

Real interactive session recorded from `./maintenance_app` over a pseudo-terminal (PTY), so every typed input appears right after its prompt.

What this session shows:
1. Load `data/sample_records.csv` (213 records covering all 100 machines `M001`–`M100`)
2. Add a new service record on `M001` (`2026-12-01`, assigned `ID #214`)
3. Add a **backdated** record on `M001` (`2026-02-20`, assigned `ID #215`)
4. Navigate `M001` history backward and forward — hitting the newest boundary and showing `ID #215` in its exact chronological position between `2026-02-05` and `2026-03-01`
5. Retrieve the latest service record for `M001`
6. Delete the backdated record (`M001`, `ID #215`)
7. Navigate `M001` history again to confirm `ID #215` is gone and neighboring records remain linked
8. Show per-machine totals (`M001`), factory-wide totals, frequent breakdown machines, and generate reports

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
Select option (1-10): 8
CSV path [data/sample_records.csv]: 
CSV load complete: 213 loaded, 0 skipped.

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
Select option (1-10): 1
Machine ID (M001-M100): M001
Date (YYYY-MM-DD): 2026-12-01
Category (Breakdown/Preventive/Inspection): Preventive
Fault (None allowed for Preventive/Inspection): None
Technician: Arjun Nair
Parts (use ';' to separate, or None): Oil filter
Downtime (hours): 1.0
Cost (Rs.): 1500
Record added successfully with ID #214.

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
Select option (1-10): 1
Machine ID (M001-M100): M001
Date (YYYY-MM-DD): 2026-02-20
Category (Breakdown/Preventive/Inspection): Inspection
Fault (None allowed for Preventive/Inspection): None
Technician: Meera Joshi
Parts (use ';' to separate, or None): None
Downtime (hours): 0.5
Cost (Rs.): 400
Record added successfully with ID #215.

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
Select option (1-10): 2
Machine ID (M001-M100): M001

Showing latest record:
  [ID #214] M001 | 2026-12-01 | Preventive | Fault: None | Tech: Arjun Nair | Parts: Oil filter | Downtime: 1.00 hrs | Cost: Rs. 1500.00
[N]ext, [P]revious, [L]atest, [Q]uit: N
Already at the newest (end) record.
[N]ext, [P]revious, [L]atest, [Q]uit: P
  [ID #5] M001 | 2026-05-05 | Breakdown | Fault: Motor overheating | Tech: Priya Menon | Parts: Cooling fan; Thermal paste | Downtime: 5.00 hrs | Cost: Rs. 7800.00
[N]ext, [P]revious, [L]atest, [Q]uit: P
  [ID #4] M001 | 2026-03-20 | Breakdown | Fault: Belt snapped | Tech: Arjun Nair | Parts: V-belt | Downtime: 3.50 hrs | Cost: Rs. 3200.00
[N]ext, [P]revious, [L]atest, [Q]uit: P
  [ID #3] M001 | 2026-03-01 | Inspection | Fault: None | Tech: Karthik Rao | Parts: None | Downtime: 0.50 hrs | Cost: Rs. 400.00
[N]ext, [P]revious, [L]atest, [Q]uit: P
  [ID #215] M001 | 2026-02-20 | Inspection | Fault: None | Tech: Meera Joshi | Parts: None | Downtime: 0.50 hrs | Cost: Rs. 400.00
[N]ext, [P]revious, [L]atest, [Q]uit: P
  [ID #6] M001 | 2026-02-05 | Inspection | Fault: Post-repair check | Tech: Karthik Rao | Parts: None | Downtime: 0.50 hrs | Cost: Rs. 300.00
[N]ext, [P]revious, [L]atest, [Q]uit: N
  [ID #215] M001 | 2026-02-20 | Inspection | Fault: None | Tech: Meera Joshi | Parts: None | Downtime: 0.50 hrs | Cost: Rs. 400.00
[N]ext, [P]revious, [L]atest, [Q]uit: L
Latest record:
  [ID #214] M001 | 2026-12-01 | Preventive | Fault: None | Tech: Arjun Nair | Parts: Oil filter | Downtime: 1.00 hrs | Cost: Rs. 1500.00
[N]ext, [P]revious, [L]atest, [Q]uit: Q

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
Select option (1-10): 3
Machine ID (M001-M100): M001
Latest service:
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
Select option (1-10): 4
Machine ID (M001-M100): M001
Record ID to delete: 215
Record deleted successfully.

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
Select option (1-10): 2
Machine ID (M001-M100): M001

Showing latest record:
  [ID #214] M001 | 2026-12-01 | Preventive | Fault: None | Tech: Arjun Nair | Parts: Oil filter | Downtime: 1.00 hrs | Cost: Rs. 1500.00
[N]ext, [P]revious, [L]atest, [Q]uit: P
  [ID #5] M001 | 2026-05-05 | Breakdown | Fault: Motor overheating | Tech: Priya Menon | Parts: Cooling fan; Thermal paste | Downtime: 5.00 hrs | Cost: Rs. 7800.00
[N]ext, [P]revious, [L]atest, [Q]uit: P
  [ID #4] M001 | 2026-03-20 | Breakdown | Fault: Belt snapped | Tech: Arjun Nair | Parts: V-belt | Downtime: 3.50 hrs | Cost: Rs. 3200.00
[N]ext, [P]revious, [L]atest, [Q]uit: P
  [ID #3] M001 | 2026-03-01 | Inspection | Fault: None | Tech: Karthik Rao | Parts: None | Downtime: 0.50 hrs | Cost: Rs. 400.00
[N]ext, [P]revious, [L]atest, [Q]uit: P
  [ID #6] M001 | 2026-02-05 | Inspection | Fault: Post-repair check | Tech: Karthik Rao | Parts: None | Downtime: 0.50 hrs | Cost: Rs. 300.00
[N]ext, [P]revious, [L]atest, [Q]uit: Q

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
Select option (1-10): 5
Machine ID (M001-M100): M001
Records: 7 | Total Downtime: 18.00 hrs | Total Cost: Rs. 24500.00 | Frequent Breakdowns: YES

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
Select option (1-10): 6
Factory Totals -> Records: 214 | Downtime: 380.75 hrs | Cost: Rs. 572400.00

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
Select option (1-10): 7
Machines with >= 3 Breakdown records within 90 days:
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
Select option (1-10): 9
Reports written to reports/maintenance_history.txt and reports/cost_report.txt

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
Select option (1-10): 10
Goodbye.
```
