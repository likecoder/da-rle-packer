@echo off
setlocal enabledelayedexpansion

echo ====================================
echo RLE Packer 测试脚本
echo ====================================
echo.

REM 检查是否存在可执行文件
if not exist "rle_packer.exe" (
    echo 错误: 未找到 rle_packer.exe
    echo 请先编译项目
    pause
    exit /b 1
)

REM 创建测试文件
echo 正在创建测试文件...

REM 创建包含重复数据的测试文件
echo 1111222233334444555566667777888899990000 > test_repeat.txt
for /l %%i in (1,1,10) do (
    echo AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA >> test_repeat.txt
    echo BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB >> test_repeat.txt
    echo CCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCCC >> test_repeat.txt
)

REM 创建包含随机数据的测试文件
echo 正在创建随机数据测试文件...
powershell -Command "$random = New-Object System.Random; for ($i=0; $i -lt 10000; $i++) { $random.Next(0, 256) | Out-File -FilePath test_random.bin -Append -Encoding byte }"

echo.
echo ====================================
echo 测试1: 压缩重复数据文件
echo ====================================
le_packer.exe -c -v test_repeat.txt test_repeat.rle
if errorlevel 1 (
    echo 测试1失败
    pause
    exit /b 1
)

echo.
echo ====================================
echo 测试2: 解压重复数据文件
echo ====================================
le_packer.exe -d test_repeat.rle test_repeat_out.txt
if errorlevel 1 (
    echo 测试2失败
    pause
    exit /b 1
)

echo.
echo ====================================
echo 测试3: 验证解压后的重复数据文件
echo ====================================
fc test_repeat.txt test_repeat_out.txt > nul
if errorlevel 1 (
    echo 测试3失败: 文件内容不匹配
    pause
    exit /b 1
) else (
    echo 测试3通过: 文件内容一致
)

echo.
echo ====================================
echo 测试4: 压缩随机数据文件
echo ====================================
le_packer.exe -c -v test_random.bin test_random.rle
if errorlevel 1 (
    echo 测试4失败
    pause
    exit /b 1
)

echo.
echo ====================================
echo 测试5: 解压随机数据文件
echo ====================================
le_packer.exe -d test_random.rle test_random_out.bin
if errorlevel 1 (
    echo 测试5失败
    pause
    exit /b 1
)

echo.
echo ====================================
echo 测试6: 验证解压后的随机数据文件
echo ====================================
fc test_random.bin test_random_out.bin > nul
if errorlevel 1 (
    echo 测试6失败: 文件内容不匹配
    pause
    exit /b 1
) else (
    echo 测试6通过: 文件内容一致
)

echo.
echo ====================================
echo 测试7: 测试帮助信息
echo ====================================
le_packer.exe -h

echo.
echo ====================================
echo 所有测试通过!
echo ====================================

REM 清理临时文件
echo 正在清理临时文件...
del test_repeat.txt
del test_repeat.rle
del test_repeat_out.txt
del test_random.bin
del test_random.rle
del test_random_out.bin

echo 清理完成。
pause