@echo off
REM Sukompiliuoja biblioteka (studentai.dll) ir programa (studentai.exe).
REM Viskas, ko reikia diegimui, sudedama i aplanka dist.

if not exist dist mkdir dist

REM 1. Biblioteka: klases Zmogus, Studentas ir pagalbines funkcijos
g++ -std=c++17 -O2 -shared -o dist\studentai.dll zmogus.cpp studentas.cpp funkcijos.cpp -Wl,--out-implib,dist\libstudentai.dll.a
if errorlevel 1 exit /b 1

REM 2. Programa: tik main.cpp, o visa kita ima is studentai.dll
g++ -std=c++17 -O2 main.cpp -Ldist -lstudentai -o dist\studentai.exe
if errorlevel 1 exit /b 1

REM 3. C++ bibliotekos, be kuriu programa neveiks kitame kompiuteryje
copy /Y C:\msys64\ucrt64\bin\libstdc++-6.dll dist\ >nul
copy /Y C:\msys64\ucrt64\bin\libgcc_s_seh-1.dll dist\ >nul
copy /Y C:\msys64\ucrt64\bin\libwinpthread-1.dll dist\ >nul

echo Paruosta: dist\studentai.exe ir dist\studentai.dll
