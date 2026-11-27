@echo off
rem ============================================================================
rem  build.bat - Bien dich ShipmentPrj bang g++ (TDM-GCC-64) cua Dev-C++
rem  Cach dung: chay build.bat trong thu muc nay, hoac mo ShipmentPrj.cpp
rem  trong Dev-C++ va nhan Compile & Run.
rem ============================================================================
set "GXX=C:\Program Files (x86)\Embarcadero\Dev-Cpp\TDM-GCC-64\bin\g++.exe"
"%GXX%" -std=c++17 -Wall -Wextra "%~dp0ShipmentPrj.cpp" -o "%~dp0ShipmentPrj.exe"
if %errorlevel%==0 (
    echo Build thanh cong: ShipmentPrj.exe
) else (
    echo Build THAT BAI - xem loi o tren.
)