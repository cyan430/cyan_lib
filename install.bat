@echo off
rem ==========================================================
rem  cyanlib 安装：把 libmain.hpp / ansiopen.hpp 复制进
rem  PATH 里最前面那个 g++ 的 include 目录，之后任何目录下
rem  都能直接 #include<libmain.hpp>
rem ==========================================================
setlocal
set "GXX="
for /f "delims=" %%i in ('where g++ 2^>nul') do (
    set "GXX=%%i"
    goto :found
)
echo [失败] 没找到 g++，请先装 MinGW，并把它的 bin 目录加进 PATH
ping -n 3 127.0.0.1 >nul
exit /b 1

:found
set "INC="
for /f "delims=" %%i in ('g++ -print-file-name^=include 2^>nul') do set "INC=%%i"
if not defined INC goto :fail_inc
copy /y "%~dp0libmain.hpp" "%INC%\" >nul 2>nul
copy /y "%~dp0ansiopen.hpp" "%INC%\" >nul 2>nul
if not exist "%INC%\libmain.hpp" goto :fail_copy
powershell -NoProfile -Command "Write-Host 'success' -ForegroundColor Green -NoNewline; Write-Host '  %INC%'" 2>nul
if errorlevel 1 echo success  %INC%
ping -n 3 127.0.0.1 >nul
exit /b 0

:fail_inc
echo [失败] 有 g++（%GXX%），但没问出它的 include 目录
ping -n 3 127.0.0.1 >nul
exit /b 1

:fail_copy
echo [失败] 写不进去：%INC% 没有写权限，用管理员身份再跑一次
ping -n 3 127.0.0.1 >nul
exit /b 1
