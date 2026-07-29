@echo off
setlocal
set PATH=%~dp0sdk\tools\utils;%PATH%
make -C sdk -j4
endlocal
