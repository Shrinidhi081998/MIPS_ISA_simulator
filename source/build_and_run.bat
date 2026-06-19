@echo off

set SRCS=src\main.c src\mips_decode.c src\mips_func_sim.c src\mips_timing_sim.c src\mips_output.c
set INCLUDES=-Iinclude
set TARGET=bin\mips_sim.exe
set INPUT=input\ece586 sample_memory_image.txt

echo Compiling...
gcc -Wall -Wextra -O2 %INCLUDES% -o %TARGET% %SRCS%

if %ERRORLEVEL% neq 0 (
    echo Build failed.
    exit /b 1
)

echo Build successful. Running simulator...
echo.
"%TARGET%" "%INPUT%"
