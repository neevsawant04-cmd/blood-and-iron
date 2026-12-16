@echo off
setlocal
cd /d "%~dp0"
where godot.exe >nul 2>nul && (godot.exe --path "%~dp0godot_project" & exit /b)
where godot4.exe >nul 2>nul && (godot4.exe --path "%~dp0godot_project" & exit /b)
echo Install Godot 4 from https://godotengine.org/download/windows/ and rerun.
pause
