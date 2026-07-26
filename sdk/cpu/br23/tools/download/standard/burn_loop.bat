@echo off
chcp 65001 >nul
cd /d %~dp0

echo ============================================
echo   杰理芯片循环烧录脚本
echo ============================================
echo.
echo 操作步骤：
echo   1. 保持本窗口运行
echo   2. 短接晶振
echo   3. 插上USB线
echo   4. 快速松开晶振短接
echo   5. 脚本会自动抓取设备并烧录
echo.
echo 按 Ctrl+C 可中止
echo ============================================
echo.

set COUNT=0

:loop
set /a COUNT+=1
echo [%TIME%] 第 %COUNT% 次尝试...

..\..\isd_download.exe -tonorflash -dev br23 -boot 0x12000 -div8 -uboot uboot.boot -app app.bin cfg_tool.bin -res tone.cfg -format all > burn_log.txt 2>&1

type burn_log.txt

findstr /i /c:"only package" burn_log.txt >nul
if errorlevel 1 (
    echo.
    echo ============================================
    echo   设备已连接！请查看上方输出
    echo   如果显示烧录成功，固件已写入
    echo ============================================
    pause
    exit /b
)

echo 设备离线，立即重试...
echo.
goto loop
