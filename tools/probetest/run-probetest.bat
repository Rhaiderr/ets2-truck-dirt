@echo off
rem Runs the probetest on this PC (needs a desktop session with the real GPU: it fails over SSH with "swap chain").
rem Run it from the folder with the DLL and probetest.exe. Output: probetest-output.txt (last line: exit=<code>).
cd /d "%~dp0"
if not exist log mkdir log
copy /y probetest.ini ets2_truck_dirt.ini > nul
copy /y probetest.ini log\ets2_truck_dirt.ini > nul
"%~dp0probetest.exe" "%~dp0ets2_truck_dirt.dll" "%~dp0ps_after.fso" "%~dp0ps_before.fso" "%~dp0log" "%~dp0." > probetest-output.txt 2>&1
echo exit=%errorlevel% >> probetest-output.txt
findstr /b /c:"mode " /c:"glass dirt ok" /c:"FAIL" /c:"tint ok" /c:"exit=" probetest-output.txt
