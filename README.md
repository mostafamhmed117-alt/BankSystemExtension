# 🏦 Bank Management System (C++) - Advanced Version

##  Overview
An advanced
**Bank Management System** that simulates real-world banking software. 
This version features a robust **User Authentication System** and a **Permission-based Access Control**,
allowing different users to have different levels of control over the system’s core functions.

---

##  Key Features

###  1. User Authentication & Security (New)
* **Secure Login:** Access is restricted via a Username and Password validation system.
* **User Management:** Ability to add, find, and manage system users (Staff/Admins).
* **Data Protection:** User credentials and permissions are stored persistently in external files.

###  2. Permission-based Control (New)
* **Granular Permissions:** Each user is assigned specific permissions (Access Denied/Granted) for every main menu option:
    * Show Clients List
    * Add New Client
    * Delete/Update Client
    * Find Client
    * Transactions Menu
    * Manage Users
* **Dynamic Menu:** The system checks user rights before executing any command, ensuring high security.

###  3. Transaction Module
* **Deposit & Withdraw:** Real-time financial operations with balance validation.
* **Total Balances:** View total net worth across accounts.

###  4. Client Management (CRUD)
* Full control over client records (Add, Update, Delete, Search) with permanent file storage.

---

##  Technologies & Concepts
* **C++ STL:** Using `vector` and `string` for efficient data handling.
* **File Handling:** Separate files for `Clients.txt` and `Users.txt`.
* **Authentication Logic:** Bitwise or Boolean-based permission systems.

---

##  Project Structure
text
Bank-System/
│── main.cpp           # App entry and Authentication logic
│── Client.cpp / .h    # Client management & Transactions
│── User.cpp / .h      # User management & Permissions logic
│── Clients.txt        # Database for clients
│── Users.txt          # Database for authorized users
└── README.md          # Documentation

##  System Logic Flow
  * ​Login Screen: User enters Username & Password.
  * ​Validation: System checks Users.txt.
  * ​Permission Check: Upon selecting any menu option, the system verifies if the logged-in user has the Permission Role for that specific action.
  * ​Access: If granted, the action executes; otherwise, an "Access Denied" message appears.
