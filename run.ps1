$ErrorActionPreference = "Stop"
Set-Location -Path $PSScriptRoot

$sqliteDir = "third_party\sqlite-amalgamation-3510200"

function Build-Text {
    Write-Host ""
    Write-Host "Building atm.exe (text backend) ..."
    & gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -o atm.exe src/main.c src/auth.c src/system.c src/ui.c src/crypto.c
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Build failed (text backend)."
        return $false
    }
    Write-Host "Build successful: atm.exe"
    return $true
}

function Build-Sqlite {
    if (-not (Test-Path "$sqliteDir\sqlite3.c") -or -not (Test-Path "$sqliteDir\sqlite3.h")) {
        Write-Host "SQLite amalgamation files are missing in $sqliteDir"
        return $false
    }

    Write-Host ""
    Write-Host "Building atm-sqlite.exe (SQLite backend) ..."
    & gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -DUSE_SQLITE -I$sqliteDir -o atm-sqlite.exe src/main.c src/auth.c src/system.c src/ui.c src/crypto.c $sqliteDir\sqlite3.c
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Build failed (SQLite backend)."
        return $false
    }
    Write-Host "Build successful: atm-sqlite.exe"
    return $true
}

function Run-Text {
    if (-not (Test-Path ".\atm.exe")) {
        Write-Host "atm.exe not found. Building first."
        if (-not (Build-Text)) {
            return
        }
    }

    Write-Host ""
    Write-Host "Starting ATM app (text backend) ..."
    & ".\atm.exe"
}

function Run-Sqlite {
    if (-not (Test-Path ".\atm-sqlite.exe")) {
        Write-Host "atm-sqlite.exe not found. Building first."
        if (-not (Build-Sqlite)) {
            return
        }
    }

    Write-Host ""
    Write-Host "Starting ATM app (SQLite backend) ..."
    & ".\atm-sqlite.exe"
}

while ($true) {
    Write-Host ""
    Write-Host "=== ATM Launcher ==="
    Write-Host "[R] Run ATM (Text Files)"
    Write-Host "[S] Run ATM (SQLite)"
    Write-Host "[B] Build ATM (Text Files)"
    Write-Host "[Q] Build ATM (SQLite)"
    Write-Host "[E] Exit Launcher"
    $choice = (Read-Host "Choose R/S/B/Q/E").Trim().ToUpper()

    switch ($choice) {
        "R" { Run-Text }
        "S" { Run-Sqlite }
        "B" { [void](Build-Text) }
        "Q" { [void](Build-Sqlite) }
        "E" {
            Write-Host "Exiting launcher."
            exit 0
        }
        default { Write-Host "Invalid choice. Use R, S, B, Q, or E." }
    }
}
