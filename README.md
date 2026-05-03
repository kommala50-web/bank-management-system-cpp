# 🏦 Bank Management System (C++)

## 📌 Overview

This project is a **console-based Bank Management System** developed in **C++** using Object-Oriented Programming and file handling.

It simulates core banking operations such as account creation, login authentication, deposit, withdrawal, fund transfer, and transaction tracking, while maintaining persistent data storage.

---

## 🚀 Key Features

### 👤 Account Management

* Create Savings and Current accounts
* Unique account number generation
* Search account by name

### 🔐 Security

* PIN-based authentication
* Account lock after 3 failed login attempts

### 💰 Banking Operations

* Deposit money
* Withdraw money with validation
* Fund transfer between accounts
* Balance inquiry

### 📊 Transaction Management

* Full transaction history
* Filter transactions (Deposits / Withdrawals)

### 🧠 Advanced Features

* Bank summary dashboard
* Account status tracking (Active / Locked)
* Input validation (name, PIN, amount)
* Data persistence using file handling
* Automatic backup system for data safety

---

## 🧱 Project Structure

```
BankManagementSystem/
│
├── main.cpp
├── Bank.cpp
├── Bank.h
├── Account.cpp
├── Account.h
├── Transaction.cpp
├── Transaction.h
├── README.md
```

---

## ⚙️ Technologies Used

* C++
* Object-Oriented Programming (OOP)
* File Handling (`fstream`)
* Standard Template Library (STL)

---

## ▶️ How to Run

### Step 1: Compile

```
g++ main.cpp Bank.cpp Account.cpp Transaction.cpp -o bank
```

### Step 2: Run

```
chcp 65001
./bank
```

*(For Windows use: `.\bank`)*

---

## 📂 Data Storage

* Data is stored in:

  ```
  bank_data.txt
  ```
* Backup file:

  ```
  bank_data.bak
  ```

---

## ⚠️ Important Notes

* PIN is stored in plain text (for demonstration purposes)
* Console-based UI
* Data persists between runs using file storage

---

## 🧪 Example Functionalities

* Create account → Receive unique Account Number
* Login → Perform transactions
* Transfer money → Between accounts
* View statements → With transaction details
* Lock account → After multiple incorrect PIN attempts

---

## 🔮 Future Improvements

* 🔐 Encrypt PIN using hashing
* 🗄️ Replace file storage with database (SQLite/MySQL)
* 🖥️ Build GUI version (Qt / JavaFX)
* 🌐 Convert into web-based application
* 📊 Add analytics & reporting

---

## 👨‍💻 Author

**Vijay**

---

## ⭐ Acknowledgment

This project was developed as part of an internship task to demonstrate understanding of:

* OOP concepts
* File handling
* System design in C++

---

## 📢 Note

This project is designed for learning and demonstration purposes.
Not intended for real-world banking use.

---
