# 🏭 Assembly Line Simulator (WS04)

## Project Overview
This project is a **C++ simulation of an assembly line**, developed using OOP principles.  
It models how customer orders are processed through a sequence of **stations** in a factory-like workflow.

### Key Features
- **Stations**: Represent inventory items (name, serial numbers, quantities, descriptions).  
- **Workstations**: Specialized stations that hold and process `CustomerOrder`s.  
- **Customer Orders**: Each order contains a customer name, product, and a list of required items.  
- **Line Manager**: Controls the sequence of workstations, moves orders through the line, and tracks completion.  
- **Utilities**: Provide parsing and token extraction for reading input files.

---

## Input Files
- `Stations1.txt` – Inventory stations (comma-delimited).  
- `Stations2.txt` – Additional stations (pipe-delimited).  
- `CustomerOrders.txt` – Customer orders with products and items.  
- `AssemblyLine.txt` – Configuration file defining workstation connections.

---

## Program Flow
1. Stations are loaded from the input files.  
2. Customer orders are queued into the pending list.  
3. The line manager assigns orders to the first station.  
4. Orders move through the assembly line, being filled where possible.  
5. Completed and incomplete orders are tracked separately.  
6. At the end, the program displays:
   - Station details (summary + full view)  
   - Orders (completed & incomplete)  
   - Final inventory  

---
