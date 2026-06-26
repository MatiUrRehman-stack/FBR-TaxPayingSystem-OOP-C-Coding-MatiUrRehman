# FBR Tax Paying Management System

> A C++ console application designed to calculate withholding tax for property buyers based on Federal Board of Revenue (FBR) rules. 

## Overview
This project is a terminal-based Tax Management System built entirely from scratch to demonstrate core Object-Oriented Programming (OOP) concepts in C++. It dynamically calculates property withholding taxes based on the user's filer status and enforces real-world property purchase restrictions.

## Core Features
* **Polymorphism & Inheritance:** Utilizes an abstract base class (`TaxPayer`) with pure virtual functions to handle specialized behaviors for derived classes (`FilerTaxPayer` and `NonFilerTaxPayer`).
* **Dynamic Memory Management:** Safely allocates and deallocates objects at runtime using pointers, preventing memory leaks via virtual destructors.
* **Business Logic Enforcement:** Automatically restricts non-filers from purchasing properties exceeding 3,000,000 PKR.

## Tax Calculation Rules

| Payer Type | Eligibility Restriction | Tax Calculation |
| :--- | :--- | :--- |
| **Filer** | No property cost limit | Standard rate applied to Property Cost |
| **Non-Filer** | Cannot exceed 3,000,000 PKR | 5.0% applied to Property Cost if eligible; otherwise 0.0 with rejection |

## Class Architecture
1. `TaxPayer`: Abstract base class containing protected attributes (Name, Type, Tax Rate, Property Cost) and pure virtual methods for tax calculation and detail output.
2. `FilerTaxPayer`: Concrete class that implements standard tax calculations and tracks the number of years the user has been a filer.
3. `NonFilerTaxPayer`: Concrete class with built-in boolean eligibility checks to prevent high-value property purchases.

## How to Run
1. Clone the repository to your local machine.
2. Compile the C++ file using any standard C++ compiler (e.g., GCC):
