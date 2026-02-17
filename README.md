# ATM Management System (C)

A terminal-based ATM management system written in C with persistent storage using text files.

The project supports:
- User registration and login
- Account creation
- Account update (country and phone only)
- Account details with interest calculation
- Account listing per user
- Deposit and withdraw transactions
- Account removal
- Ownership transfer to another user

Data is persisted in:
- `data/users.txt`
- `data/records.txt`

## Project Structure

```text
.
|-- data/
|   |-- users.txt
|   `-- records.txt
|-- src/
|   |-- header.h
|   |-- main.c
|   |-- auth.c
|   `-- system.c
|-- Makefile
|-- requirments.md
|-- audit.md
`-- README.md
```

## Features Implemented

1. Registration
- New users can register.
- Username uniqueness is enforced.
- Users are saved to `data/users.txt`.

2. Update Account Information
- Users can update only:
  - Country
  - Phone number
- Updates are persisted to `data/records.txt`.

3. Check Account Details + Interest
- Users can check one owned account at a time.
- Interest logic:
  - `savings`: 7% annually, shown as monthly payout (`balance * 0.07 / 12`)
  - `fixed01`: 4% for 1 year
  - `fixed02`: 5% for 2 years
  - `fixed03`: 8% for 3 years
  - `current`: no interest

4. Transactions
- Deposit and withdraw are supported.
- `fixed01`, `fixed02`, `fixed03` cannot transact.
- Withdrawals cannot exceed balance.
- Changes persist in `data/records.txt`.

5. Remove Account
- Users can remove their own accounts.
- Records are deleted from `data/records.txt`.

6. Transfer Ownership
- Users can transfer owned accounts to another existing user.
- Ownership changes are persisted.

## Data Format

### `data/users.txt`
```text
id username password
```
Example:
```text
0 Alice q1w2e3r4t5y6
1 Michel q1w2e3r4t5y6
```

### `data/records.txt`
```text
id user_id username account_id creation_date country phone balance account_type
```
Example:
```text
0 0 Alice 834213 10/10/2012 UK 291231392 1001.20 savings
```

## Build and Run

### Prerequisites
- GCC or Clang
- `make`

### Linux/macOS
```bash
make
./atm
```

### Windows (MinGW/MSYS2)
```bash
make
./atm.exe
```

### Windows PowerShell (recommended in this repo)
Build manually:
```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -o atm.exe src/main.c src/auth.c src/system.c
.\atm.exe
```

Use launcher script (run/build/exit menu):
```powershell
powershell -ExecutionPolicy Bypass -File .\run.ps1
```

## Clean Build Artifacts

```bash
make clean
```

## Notes

- Input values are validated (numeric parsing, menu bounds, date format).
- Account IDs are unique system-wide.
- Country and phone are stored as single tokens (no spaces).
