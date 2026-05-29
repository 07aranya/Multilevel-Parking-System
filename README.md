# Multi-Level Parking Management System

A robust, interactive terminal-based multi-level parking lot management system written entirely in C. This project simulates the real-time allocation, tracking, and billing of vehicles across multiple parking levels, featuring a custom WASD manual driving simulation and real-time dashboard.

---

## 🚀 Features
* **Multi-Floor Tracking:** Dynamically manages vehicle capacity across different levels with a live visual dashboard.
* **Interactive Parking Simulation:** Features a built-in WASD driving mode to manually navigate and park vehicles in their allocated spots.
* **Automated Spot Allocation & Valet:** Efficiently assigns the nearest available parking space upon entry, with an optional valet bypass.
* **Ticketing & VIP Billing:** Calculates parking duration, generates automated exit receipts, and applies percentage-based discounts for VIP members.
* **Real-Time Capacity Checks:** Provides administrators with an instant view of available versus occupied spots.
* **Data Persistence:** Utilizes file handling (`.dat` and `.txt`) to save parking states and log revenue transactions across sessions.

## 🛠️ Tech Stack
* **Language:** C
* **Environment:** Windows (Utilizes `windows.h` and `conio.h` for cursor control, custom ANSI colors, and real-time keyboard inputs).
* **Core Concepts:** Pointers, Structs, Dynamic Memory Allocation, Time Tracking (`time.h`), and File Handling.
