# PrimeFix Motors — Vehicle Service Center Management System

A menu-driven C console application built to manage day-to-day operations of a vehicle service center. It handles customer records, service package bookings, live timetable scheduling, spare parts inventory, billing, and persistent file storage.

## Features

- **Customer & Vehicle Management**
  - Register new customers with input validation (name, Sri Lankan NIC format 10/12 digits, phone number, and vehicle registration format `AAA-0000`).
  - Search customers by name and view full vehicle/service details.
  - Track and update vehicle repair status (`Checked In`, `Under Repair`, `Ready for Pickup`, `Collected`).

- **Services & Appointment Scheduling**
  - Three tiered service packages (Basic Maintenance, Performance & Repair, Premium Full Care).
  - Live weekly timetable (Monday–Saturday, 8:00 AM–5:00 PM) with automatic slot booking.
  - Persistent appointment history and bill logging.

- **Spare Parts & Inventory Management**
  - View full spare parts inventory and pricing.
  - Automatic low-stock alerts (items below 50 units).
  - Admin-protected bulk stock purchases (deducted from system balance) and price updates.

- **Billing & Payments**
  - Process payments for service packages, full body washes (Bike, Car, SUV), and spare parts purchases.
  - Automatic change calculation, receipt generation, and real-time system balance tracking.

- **Admin Panel (Password Protected)**
  - Login with 3-attempt limit and password reset functionality (8-character passwords).
  - Delete customer records, view current system balance, and inspect appointment history.

## Project Structure

- `VehicleServiceCenterSystem.c` — Main source code.
- `database/` — Customer and vehicle records (`Names.txt`, `ID.txt`, `PhoneNumber.txt`, `VehicleNo.txt`, `Model.txt`, `Status.txt`).
- `Inventory/` — Spare parts catalog, quantities, and prices.
- `System/` — Admin password, system balance, and weekly timetable state.
- `Booking/` — Appointment logs, dates, and times.

## How to Compile & Run

1. Make sure the `database/`, `Inventory/`, `System/`, and `Booking/` folders exist in the same directory as the executable.
2. Compile using GCC:
   ```bash
   gcc VehicleServiceCenterSystem.c -o PrimeFixMotors
