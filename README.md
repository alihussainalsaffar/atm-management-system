# ATM Management System (C)

A terminal ATM management system written in C with two persistence backends:
- Text files (`data/users.txt`, `data/records.txt`)
- SQLite (`data/atm.db`)

The project includes these bonus upgrades:
- Improved terminal UI (colored status messages + structured sections)
- Password encryption (SHA-256 hash storage)
- Custom Makefile with backend-specific targets
- SQLite integration using vendored SQLite amalgamation

## Features

- Register and login users
- Create accounts
- Update account country/phone
- Check account details and interest
- List all owned accounts
- Deposit/withdraw transactions
- Remove account
- Transfer ownership

## Bonus Implementations

1. Improved TUI
- Colored `INFO`, `OK`, `WARN`, `ERROR` messages
- Clear section headers for each action
- Backend indicator shown in the menu

2. Password encryption
- Passwords are stored as `sha256$<64-hex>`
- Legacy plaintext users are still supported for login
- Legacy plaintext passwords auto-migrate to hashed format after successful login

3. Custom Makefile
- Separate `text` and `sqlite` build targets
- Dedicated run targets for each backend

4. SQLite integration
- SQLite backend compiled with `USE_SQLITE`
- Uses vendored SQLite source in `third_party/sqlite-amalgamation-3510200/`
- Database and schema are auto-created at startup (`data/atm.db`)

## Project Structure

```text
.
|-- data/
|   |-- users.txt
|   |-- records.txt
|   `-- atm.db                           # created when SQLite backend runs
|-- src/
|   |-- header.h
|   |-- main.c
|   |-- auth.c
|   |-- system.c
|   |-- ui.c
|   `-- crypto.c
|-- third_party/
|   `-- sqlite-amalgamation-3510200/
|       |-- sqlite3.c
|       |-- sqlite3.h
|       `-- sqlite3ext.h
|-- Makefile
|-- run.ps1
|-- requirments.md
|-- audit.md
`-- README.md
```

## Build and Run

## Prerequisites

- GCC/Clang
- Optional: `make`

No external SQLite installation is required for SQLite mode because the repo includes SQLite amalgamation source.

## Custom Makefile targets

```bash
make text        # build atm (text-file backend)
make sqlite      # build atm-sqlite (SQLite backend)
make run         # build + run text backend
make run-sqlite  # build + run SQLite backend
make clean
```

## Manual build (PowerShell)

Text backend:
```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -o atm.exe src/main.c src/auth.c src/system.c src/ui.c src/crypto.c
.\atm.exe
```

SQLite backend:
```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -DUSE_SQLITE -Ithird_party\sqlite-amalgamation-3510200 -o atm-sqlite.exe src/main.c src/auth.c src/system.c src/ui.c src/crypto.c third_party\sqlite-amalgamation-3510200\sqlite3.c
.\atm-sqlite.exe
```

## Launcher script (PowerShell)

```powershell
powershell -ExecutionPolicy Bypass -File .\run.ps1
```

Launcher options:
- `R`: Run text backend
- `S`: Run SQLite backend
- `B`: Build text backend
- `Q`: Build SQLite backend
- `E`: Exit

## Storage formats

## Text users file (`data/users.txt`)

```text
id username password_hash
```
Example:
```text
0 Alice sha256$40f598cc76550d29043b4ce234a5e4a0f2e5951a113baec2831f91d520f3db4a
```

## Text records file (`data/records.txt`)

```text
id user_id username account_id creation_date country phone balance account_type
```

## SQLite tables

- `users(id, username, password)`
- `accounts(id, user_id, username, account_id, creation_month, creation_day, creation_year, country, phone, balance, account_type)`

## Notes

- Account IDs are globally unique.
- Fixed accounts (`fixed01`, `fixed02`, `fixed03`) cannot transact.
- Validation and error messages are explicit per failure case.
