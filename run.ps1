$ErrorActionPreference = "Stop"
Set-Location -Path $PSScriptRoot

function Build-Atm {
    Write-Host ""
    Write-Host "Building atm.exe ..."
    & gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -o atm.exe src/main.c src/auth.c src/system.c
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Build failed."
        return $false
    }
    Write-Host "Build successful."
    return $true
}

function Run-Atm {
    if (-not (Test-Path ".\atm.exe")) {
        Write-Host "atm.exe not found. Building first."
        if (-not (Build-Atm)) {
            return
        }
    }

    Write-Host ""
    Write-Host "Starting ATM app ..."
    & ".\atm.exe"
}

while ($true) {
    Write-Host ""
    Write-Host "=== ATM Launcher ==="
    Write-Host "[R] Run ATM"
    Write-Host "[B] Build ATM"
    Write-Host "[E] Exit Launcher"
    $choice = (Read-Host "Choose R/B/E").Trim().ToUpper()

    switch ($choice) {
        "R" { Run-Atm }
        "B" { [void](Build-Atm) }
        "E" {
            Write-Host "Exiting launcher."
            exit 0
        }
        default { Write-Host "Invalid choice. Use R, B, or E." }
    }
}
