@echo off
REM ================================================================
REM Hospital Queue Management System - Quick Launcher
REM ================================================================

echo.
echo ╔════════════════════════════════════════════════════════╗
echo ║   Hospital Queue Management System                     ║
echo ║   Quick Launcher                                       ║
echo ╚════════════════════════════════════════════════════════╝
echo.

REM Check if npm is available
npm -v >nul 2>&1
if errorlevel 1 (
    echo [!] ERROR: npm is not installed!
    echo [!] Please install Node.js from https://nodejs.org
    pause
    exit /b 1
)

REM Check if node_modules exists
if not exist "node_modules" (
    echo [*] Installing dependencies...
    call npm install
    if errorlevel 1 (
        echo [!] Failed to install dependencies
        pause
        exit /b 1
    )
)

REM Create data directory if it doesn't exist
if not exist "data" (
    echo [*] Creating data directory...
    mkdir data
)

REM Start the server in PowerShell
echo [*] Starting Web Server...
echo.
start powershell -NoExit -Command "cd '%cd%' && npm run dev"

REM Wait a bit for server to start
echo [*] Waiting for server to start...
timeout /t 3 /nobreak

REM Open browser
echo [*] Opening Web Interface...
start http://localhost:3000

echo.
echo ╔════════════════════════════════════════════════════════╗
echo ║   ✓ Application Started!                              ║
echo ║                                                        ║
echo ║   Web Interface: http://localhost:3000                ║
echo ║   Terminal: Opened in PowerShell                      ║
echo ║                                                        ║
echo ║   Keep the terminal open while using the app          ║
echo ╚════════════════════════════════════════════════════════╝
echo.

pause