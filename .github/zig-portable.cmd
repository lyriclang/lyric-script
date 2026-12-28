@echo off
rem zig-portable for Windows; see the sh script of this name.
rem No parenthesised block around %%*: an argument may hold a ")".
if "%~1"=="cc" goto cc
"%ZIG_REAL%" %*
exit /b %ERRORLEVEL%
:cc
"%ZIG_REAL%" %* -target "%ZIG_TARGET%"
exit /b %ERRORLEVEL%
