# 🏧 ATM Management System (C Project)

## 📌 Objective

The objective of this project is to demonstrate programming logic skills and the ability to adapt to the C programming language.

You are not required to build the project from scratch. Instead, you must:
- Improve and refactor an existing ATM system
- Add missing features
- Implement file manipulation and data persistence

---

## 🛠 Technologies

- C Programming Language
- File I/O
- Data Structures
- Memory Management
- Makefile
- Terminal UI
- (Bonus) Pipes & Child Processes
- (Bonus) SQLite

---

## 📂 Project Structure

.
├── data
│ ├── records.txt
│ └── users.txt
├── Makefile
└── src
├── auth.c
├── header.h
├── main.c
└── system.c


---

## 📁 Data Files

### users.txt

Stores user credentials.

**Format:**

id name password


**Example:**

0 Alice 1234password
1 Michel password1234


---

### records.txt

Stores account information.

**Format:**

id user_id username account_id creation_date country phone balance account_type


**Example:**

0 0 Alice 0 10/02/2020 german 986134231 11090830.00 current
1 1 Michel 2 10/10/2021 portugal 914134431 1920.42 savings
2 0 Alice 1 10/10/2000 finland 986134231 1234.21 savings


---

# ✅ Required Features

---

## 1️⃣ Registration

- Users must be able to register.
- Usernames must be unique.
- New users must be saved into `users.txt`.

---

## 2️⃣ Update Account Information

Users can update:

- Country
- Phone number

### Process:

1. Ask for account ID.
2. Ask which field to update.
3. Save changes into `records.txt`.

Only **country** and **phone number** can be modified.

---

## 3️⃣ Check Account Details

Users can view one account at a time.

### Process:

1. Ask for account ID.
2. Display account information.
3. Calculate interest depending on account type.

### Interest Rates

| Account Type | Interest Rate |
|--------------|--------------|
| savings      | 7%           |
| fixed01      | 4% (1 year)  |
| fixed02      | 5% (2 years) |
| fixed03      | 8% (3 years) |
| current      | No interest  |

### Example Output

Savings account:

Deposit date: 10/10/2002
Balance: $1023.20

You will get $5.97 as interest on day 10 of every month.


Current account:

You will not get interests because the account is of type current.


---

## 4️⃣ Make Transactions

Users can:

- Deposit money
- Withdraw money

### Rules:

- Transactions must update `records.txt`.
- `fixed01`, `fixed02`, `fixed03` accounts cannot make transactions.
- Show an error message if attempted.

---

## 5️⃣ Remove Account

- Users can delete their own accounts.
- The account must be removed from `records.txt`.
- Changes must persist after program restart.

---

## 6️⃣ Transfer Account Ownership

Users can transfer account ownership to another user.

### Process:

1. Identify account ID.
2. Identify the target username.
3. Update ownership in `records.txt`.
4. Save changes.

---

# 🎁 Bonus Features

## 🔔 Real-Time Transfer Notification

When ownership is transferred:

- The receiving user should be instantly notified.
- Can be implemented using:
  - Pipes
  - Child processes
  - Inter-process communication (IPC)

Example:

You have received an account from Alice.


---

## 💻 Additional Bonus Ideas

- Improved Terminal UI (TUI)
- Password encryption
- Custom Makefile
- SQLite database integration

---

# 📚 Concepts Covered

- C Fundamentals
- File Manipulation
- Data Structures
- Memory Management
- Process Communication
- Makefile Usage
- CLI Interface Design

---

# 🚀 Learning Outcomes

By completing this project, you will:

- Improve file handling skills in C
- Implement real-world system logic
- Understand persistent storage
- Practice modular programming
- Work with multi-process communication