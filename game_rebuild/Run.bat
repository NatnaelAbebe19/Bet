@echo off
title VisionViewer Rebuild Launcher
echo ========================================
echo   VisionViewer Premium Betting Terminal
echo ========================================
echo.
echo Starting backend server...
start /b python backend/server.py
echo.
echo Waiting for server to initialize...
timeout /t 3 >nul
echo.
echo Opening betting terminal in browser...
start http://localhost:8000
echo.
echo ========================================
echo Terminal is running. Close this window 
echo to stop the server.
echo ========================================
pause
