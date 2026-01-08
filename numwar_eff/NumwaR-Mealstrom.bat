@echo off

echo start

cd /d "C:\Users\Lenovo\Desktop\code\c\code\bigprogram\numwar_eff"

set COMPILER=E:\Dev-Cpp\MinGW64\bin\g++.exe
set WINDRES=E:\Dev-Cpp\MinGW64\bin\windres.exe


if exist app.rc (
    %WINDRES% app.rc -O coff -o app.res
    if %errorlevel% neq 0 (
        echo no
        pause
        exit /b 1
    )
) else (
    echo no app
)

if exist app.res (
    %COMPILER% main.cpp app.res -o main.exe -std=c++11 -leasyx -lgdi32 -lole32 -lwinmm -lws2_32
) else (
    %COMPILER% main.cpp -o main.exe -std=c++11 -leasyx -lgdi32 -lole32 -lwinmm -lws2_32
)

echo return %errorlevel%
if %errorlevel%==0 (
    echo yes
) else (
    echo no
)

        