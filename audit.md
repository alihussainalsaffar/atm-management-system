# 🧪 Functional Testing Checklist

> ⚠️ Note: Confirm the data storage method used in the project  
> (e.g., text files like `./data/users.txt` and `./data/records.txt` or a relational database such as SQLite).

---

## 👤 User Registration & Validation

### 1️⃣ Register New User

- Open the application.
- Register a new user:
  - **Name:** Marcus
  - **Password:** q1w2e3r4t5y6

✅ Is this user saved in the data storage (`./data/users.txt` or database)?  
✅ Are all credentials correct (name and password)?

---

### 2️⃣ Duplicate Registration Test

- Re-register the user **Alice**.

✅ Did the application display an error stating that this user already exists?

---

### 3️⃣ Unique Username Validation

- Open the data storage (`./data/users.txt` or database).

✅ Are all usernames unique?  
(e.g., no repetition of the name *Alice*)

---

## 🔐 Login Test

- Try logging in as **Alice**.

✅ Was Alice able to enter the main menu?

---

# 🏦 Account Management Tests

---

## ✏️ Update Account (Invalid Account Test)

- Login as **Alice**.
- Create two accounts.
- Select **"Update information of account"**.
- Choose an account number that does NOT exist.

✅ Did the application display an error message stating the account does not exist?

---

## ✏️ Update Account (Valid Account Test)

- Login as **Alice**.
- Select **"Update information of account"**.
- Choose one of the created accounts.

✅ Did the application prompt a choice between updating:
- Phone number
- Country

---

## 📱 Update Phone Number

- Update the phone number of one account.

✅ Was the phone number updated:
- In the application?
- In the data storage (`records.txt` or database)?

---

## 🌍 Update Country

- Update the country of one account.

✅ Was the country updated:
- In the application?
- In the data storage (`records.txt` or database)?

---

# 💰 Interest Calculation Tests

---

## 🟢 Savings Account Test

Create a new account with:

- Date: `10/10/2012`
- Account number: `834213`
- Country: `UK`
- Phone: `291231392`
- Deposit: `$1001.20`
- Type: `saving`

Then select **"Check accounts"** and choose this account.

✅ Did the system display:
- Account information
- Interest gain of **$5.84**
- On day 10 of every month?

---

## 🔵 Fixed01 Account Test (1 Year - 4%)

Create an account:

- Account number: `320421`
- Type: `fixed01`
- Same remaining details as previous test

Check the account.

✅ Did the system display:
- Account information
- Interest gain of **$40.05**
- On `10/10/2013`?

---

## 🟡 Fixed02 Account Test (2 Years - 5%)

Create an account:

- Account number: `3214`
- Type: `fixed02`

Check the account.

✅ Did the system display:
- Account information
- Interest gain of **$100.12**
- On `10/10/2014`?

---

## 🔴 Fixed03 Account Test (3 Years - 8%)

Create an account:

- Account number: `3212`
- Type: `fixed03`

Check the account.

✅ Did the system display:
- Account information
- Interest gain of **$240.29**
- On `10/10/2015`?

---

# 💳 Transaction Tests

---

## 🚫 Fixed Account Transaction Restriction

- Login as **Alice**
- Select **"Make transaction"**
- Choose account `3212` (fixed03)

✅ Was an error displayed stating transactions are not allowed for fixed accounts?

---

## 💸 Withdraw Test

- Select account `834213`
- Attempt to withdraw money

✅ Were you able to withdraw?  
✅ Was the withdrawal updated in the data storage?  
✅ Does the system prevent withdrawing more than the available balance?

---

## 💰 Deposit Test

- Deposit money into account `834213`

✅ Were you able to deposit money?  
✅ Was the data storage updated?

---

# 🗑 Remove Account Tests

---

## Valid Account Deletion

- Login as **Alice**
- Select **"Remove existing account"**
- Remove accounts:
  - `834213`
  - `320421`
  - `3214`

✅ Were these accounts deleted:
- In the application?
- In the data storage?

---

## Invalid Account Deletion

- Attempt to remove a non-existing account

✅ Did the system display an error stating the account does not exist?

---

# 🔄 Transfer Ownership Test

---

## Transfer to Another User

1. Create a new user named **Michel**
2. Login as **Alice**
3. Select **"Transfer owner"**
4. Transfer account `3212` to Michel

✅ Was the ownership transferred successfully?  
✅ Was the update reflected in both:
- Application
- Data storage?

---

# 🎁 Bonus Evaluation

---

## 🔔 Real-Time Notification

- Open two terminals
- Login as two different users
- Transfer ownership

+ Was the receiving user instantly notified?

---

## 🖥 Interface & Security

+ Did the student improve the terminal interface?
+ Is the password stored encrypted in `users.txt` or database?
+ Did the student implement a relational database?
+ Did the student create their own Makefile?
+ Did the student add additional features?
+ Did the student optimize the provided code?

---
