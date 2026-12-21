@echo off
setlocal
cd /d "%~dp0"
where cl >nul 2>&1 || (echo Open this script in the VS x64 Native Tools Command Prompt. & exit /b 1)
if not exist run mkdir run
cl /nologo /EHsc /source-charset:utf-8 /execution-charset:.936 /D_CRT_SECURE_NO_WARNINGS /Fo:run\main.obj /Fe:run\market.exe main.cpp || exit /b 1
cd run
for %%f in (User Product) do if not exist %%f.txt copy ..\demo\%%f.txt . >nul
for %%f in (Gift Sales Cost bulletin comment) do if not exist %%f.txt type nul >%%f.txt
chcp 936 >nul
market.exe
