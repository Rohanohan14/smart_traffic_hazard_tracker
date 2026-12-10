# Smart Traffic Pothole & Hazard Tracker

A C programming project (PBL) that records road hazards such as potholes, waterlogging,
broken signals and accidents, classifies their priority and stores them in files.

## Project structure

| Path | Contents |
|---|---|
| `src/module1_hazard.c` | Module 1: programming fundamentals and algorithm design |
| `src/module2_hazard_analysis.c` | Module 2: expressions, control statements, arrays and strings |
| `src/module3_functions_pointers.c` | Module 3: functions and pointers |
| `src/module4_structures_unions.c` | Module 4: structures, unions and user-defined data types |
| `src/module5_memory_files.c` | Module 5: dynamic memory allocation and file handling |
| `src/smart_traffic_hazard_tracker.c` | Combined menu-driven program using all five modules |
| `flowcharts/` | Flowchart of each module |
| `screenshots/` | Program output screenshots |

## Build and run

Requires GCC.

```
gcc -Wall -Wextra -o tracker src/smart_traffic_hazard_tracker.c
./tracker
```

Any module program can be built the same way, for example:

```
gcc -Wall -Wextra -o module3 src/module3_functions_pointers.c
./module3
```

## Combined program features

1. Add, view, search and update hazards (road, zone, severity, date, status)
2. Severity summary: total, average, lowest/highest, priority counts, repair cost
3. Zone-wise hazard matrix
4. Escalate severity (call by value and call by reference demo)
5. Save to `hazards.txt` (text) and `hazards.dat` (binary), loaded automatically at start-up
6. Read any single record directly from the binary file using `fseek`

## Notes

* Input values for text fields can contain spaces (for example `Station Rd`).
* The size of the binary file depends on the compiler; the figures in the report come from 64-bit GCC.
