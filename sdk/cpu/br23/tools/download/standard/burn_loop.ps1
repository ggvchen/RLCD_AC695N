# 杰理芯片循环烧录脚本 (PowerShell版)
# 通过快速检测USB设备来触发烧录

$isdPath = "C:\Users\ggvch\Documents\solo\jc\AC695N_SDK\sdk\cpu\br23\tools\isd_download.exe"
$workDir = "C:\Users\ggvch\Documents\solo\jc\AC695N_SDK\sdk\cpu\br23\tools\download\standard"
Set-Location $workDir

Write-Host "============================================" -ForegroundColor Cyan
Write-Host "  杰理芯片循环烧录脚本 (快速版)" -ForegroundColor Cyan
Write-Host "============================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "操作步骤：" -ForegroundColor Yellow
Write-Host "  1. 保持本窗口运行"
Write-Host "  2. 短接晶振"
Write-Host "  3. 插上USB线"
Write-Host "  4. 快速松开晶振短接"
Write-Host "  5. 脚本会自动抓取设备并烧录"
Write-Host ""
Write-Host "按 Ctrl+C 可中止" -ForegroundColor Red
Write-Host "============================================" -ForegroundColor Cyan
Write-Host ""

# 记录初始USB设备数量
$initialDevices = @(Get-WmiObject Win32_PnPEntity | Where-Object { $_.DeviceID -match "USB" })
Write-Host "当前USB设备数: $($initialDevices.Count)"
Write-Host ""

$count = 0

while ($true) {
    $count++
    
    # 快速检测USB设备变化
    $currentDevices = @(Get-WmiObject Win32_PnPEntity | Where-Object { $_.DeviceID -match "USB" })
    
    if ($currentDevices.Count -ne $initialDevices.Count) {
        Write-Host "[$(Get-Date -Format 'HH:mm:ss.fff')] 检测到USB设备变化！当前设备数: $($currentDevices.Count)" -ForegroundColor Green
        
        # 列出新设备
        $newDevices = Compare-Object -ReferenceObject $initialDevices -DifferenceObject $currentDevices -Property Name
        if ($newDevices) {
            foreach ($dev in $newDevices) {
                if ($dev.SideIndicator -eq "=>") {
                    Write-Host "  新设备: $($dev.Name)" -ForegroundColor Yellow
                }
            }
        }
        
        # 立即运行烧录工具
        Write-Host ""
        Write-Host "正在尝试烧录..." -ForegroundColor Green
        $output = & $isdPath -tonorflash -dev br23 -boot 0x12000 -div8 -uboot uboot.boot -app app.bin cfg_tool.bin -res tone.cfg -format all 2>&1
        $output | ForEach-Object { Write-Host $_ }
        
        # 检查是否烧录成功
        $outputStr = $output | Out-String
        if ($outputStr -notmatch "only package") {
            Write-Host ""
            Write-Host "============================================" -ForegroundColor Green
            Write-Host "  烧录流程已完成！请查看上方输出" -ForegroundColor Green
            Write-Host "============================================" -ForegroundColor Green
            Read-Host "按回车退出"
            exit
        }
        
        Write-Host "烧录失败，继续等待设备..." -ForegroundColor Red
        $initialDevices = $currentDevices
    }
    
    if ($count % 10 -eq 0) {
        Write-Host "[$(Get-Date -Format 'HH:mm:ss')] 等待设备... (第 $count 次检测)"
    }
    
    Start-Sleep -Milliseconds 200
}
