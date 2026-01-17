# Shop Billing Management System (C++)

## Overview
This is a **console-based Shop Billing Management System** developed in **C++**.  
The program simulates billing for multiple shops and generates a detailed bill with taxes, discounts, and payment handling.

The system allows users to purchase items from different shops, apply discounts, calculate CGST & SGST, and complete payment using multiple payment methods.

---

## Shops Included
The system supports **four different shops**:

1. Cloth Shop  
2. Electronics Shop  
3. Utensils Shop (with Crockery submenu)  
4. Grocery Shop  

Each shop has:
- Predefined items
- Fixed prices
- Multiple brands
- Unit-based quantity handling

---

## Key Features
- Menu-driven console interface  
- Brand selection for each product  
- Quantity-based billing  
- CGST and SGST calculation per shop  
- Item-wise discount handling  
- Extra discount logic for utensils (12 quantity rule)  
- Separate shop-wise bill viewing  
- Final combined bill  
- Item deletion before payment  
- Multiple payment modes:
  - Credit Card
  - Debit Card
  - UPI
  - Cash (with change return)

---

## Crockery Logic (Utensils Shop)
- Crockery items are handled via a **separate submenu**
- Items are sold in sets or dozens
- Additional discounts are applied automatically
- Crockery bill can be viewed along with utensil bill

---

## Billing Details
The bill displays:
- Item name
- Brand
- Quantity
- Unit
- Unit price
- Discount amount
- Final price per item
- Total CGST
- Total SGST
- Total discount
- Final payable amount

---

## Payment System
- Supports **partial payments**
- Allows mixed payment methods
- Cash payment supports extra amount and change return
- Payment continues until the full amount is paid

---

## Technologies Used
- Language: **C++**
- Header Files:
  - `<iostream>`
  - `<iomanip>`
  - `<cstring>`

---

## How to Run
1. Open the project in any C++ compiler (Turbo C++, Dev C++, Code::Blocks, or VS Code with MinGW)
2. Compile the file
3. Run the executable
4. Follow the on-screen menu instructions

---

## Project Type
- Console Application
- Educational / Academic Project
- Billing & Management System

---

## Author
**Chetan Dhapkas**
