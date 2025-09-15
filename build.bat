@echo off
echo Building QuikC...

REM Try different compilers
where tcc >nul 2>&1
if %errorlevel% == 0 (
    echo Using Turbo C
    tcc -Iinclude -o build\quikc.exe src\*.c
    goto :done
)

where bcc32 >nul 2>&1
if %errorlevel% == 0 (
    echo Using Borland C++
    bcc32 -Iinclude -ebuild\quikc.exe src\*.c
    goto :done
)

where gcc >nul 2>&1
if %errorlevel% == 0 (
    echo Using GCC
    gcc -Wall -std=c99 -Iinclude src\*.c -o build\quikc.exe
    goto :done
)

where clang >nul 2>&1
if %errorlevel% == 0 (
    echo Using Clang
    clang -Wall -std=c99 -Iinclude src\*.c -o build\quikc.exe
    goto :done
)

REM Try to find and use MSVC
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
if %errorlevel% == 0 (
    echo Using MSVC
    cl /nologo /Iinclude src\*.c /Fe:build\quikc.exe
    goto :done
)

echo No suitable compiler found. Please install:
echo - MinGW-w64 (for gcc)
echo - LLVM (for clang)  
echo - Visual Studio (for cl.exe)

:done
echo Build complete!