# LabVault — Lab Equipment Inventory System

A C++ console application for managing laboratory equipment across a university. Built using OOP principles with file-based data persistence.

## Features

- **Multi-role login** — Admin, Lab Technician, Student, and Department Head
- **Equipment management** — Add, remove, update, and view equipment inventory
- **Issue tracking** — Track which equipment has been issued and to whom
- **Request system** — Students and staff can submit equipment requests
- **Inventory summary** — View availability stats and equipment condition reports
- **Secure login** — 3-attempt lockout system per role

## Tech Stack

- **Language:** C++ (compiled with g++)
- **Storage:** Text file-based (CSV format)

## How to Run

1. Compile the source file:
   ```bash
   g++ Compilation.cpp -o labvault
   ```
2. Make sure all `.txt` data files are in the same directory
3. Run:
   ```bash
   ./labvault
   ```

## Project Structure

```
C_OOP/
├── Compilation.cpp
├── Equipment Master List.txt
├── inventory_summary.txt
├── issued.txt
├── requests.txt
├── staff_personal.txt
├── students_personal.txt
└── (accounts files)
```
