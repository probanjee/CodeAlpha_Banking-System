# CodeAlpha_Banking-System
Advanced Banking System built in C++ demonstrating object-oriented design, user authentication, account management, transaction history, and interest calculation with robust input validation.
# 🏦 Advanced Banking System in C++

A console-based **Advanced Banking System** implemented in **C++**, simulating real-world banking operations such as **user registration, secure login, account management, transactions, fund transfers, and interest calculation**.  
The project follows **object-oriented programming principles** and includes strong **input validation** for reliability.

---

## 🚀 Features

- 👤 User registration & authentication
- 🔐 Admin login for system overview
- 💳 Savings & Checking account support
- 💰 Deposit & withdrawal operations
- 🔁 Fund transfer between accounts
- 📜 Transaction history with timestamps
- 📈 Interest calculation for savings accounts
- 🛡️ Robust input validation to prevent crashes
- 🧱 Clean OOP design with multiple classes

---

## 🛠️ Technologies Used

- **Language:** C++
- **Core Concepts:**  
  - Object-Oriented Programming (OOP)  
  - Encapsulation & Abstraction  
  - STL Containers (`vector`)  
  - Input validation (`limits`)  
- **Utilities:**  
  - Time handling (`ctime`)  
  - Output formatting (`iomanip`)

---

## 🧠 System Design Overview

### 1️⃣ Transaction Class
- Stores transaction type, amount, and timestamp
- Automatically records date and time for every transaction

### 2️⃣ Account Class
- Manages:
  - Account number
  - Balance
  - Transaction history
  - Account type (Savings / Checking)
- Handles deposits, withdrawals, transfers, and interest calculation

### 3️⃣ Customer Class
- Stores user credentials
- Links a customer directly to their bank account
- Provides secure login verification

### 4️⃣ Main Banking System
- Menu-driven interface
- Handles:
  - User registration
  - Login sessions
  - Admin access
  - All banking operations

---

## 📥 How the System Works

1. User registers with a username, password, and account type  
2. System assigns a unique account number  
3. Logged-in users can:
   - Deposit money
   - Withdraw money
   - Transfer funds
   - View balance
   - Check transaction history
   - Calculate interest (Savings only)
4. Admin can view all customer accounts and balances
Username: admin
Password: admin123

---

## ▶️ How to Compile and Run

```bash
g++ banking_system.cpp -o banking_system
./banking_system
