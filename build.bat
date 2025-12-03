@echo off
setlocal enabledelayedexpansion

echo ====================================
echo RLE Packer 构建脚本
echo ====================================
echo.

REM 检查是否安装了Visual Studio
dir "C:\Program Files (x86)\Microsoft Visual Studio" > nul 2>&1
if errorlevel 1 (
    echo 错误: 未找到 Visual Studio
    echo 请安装 Visual Studio 或使用 CMake 构建
    pause
    exit /b 1
)

REM 查找最新的 Visual Studio 版本
for /d %%i in ("C:\Program Files (x86)\Microsoft Visual Studio\20*" "C:\Program Files\Microsoft Visual Studio\20*") do (
    if exist "%%i\BuildTools\bin\Hostx64\x64\cl.exe" (
        set VS_PATH=%%i
    )
)

if not defined VS_PATH (
    echo 错误: 未找到 Visual Studio Build Tools
    echo 请安装 Visual Studio Build Tools 2019 或更高版本
    pause
    exit /b 1
)

echo 找到 Visual Studio: !VS_PATH!
echo.

REM 设置环境变量
echo 正在设置 Visual Studio 环境变量...
call "!VS_PATH!\BuildTools\bin\Hostx64\x64\vcvars64.bat" > nul
echo.

REM 创建构建目录
if not exist "build" mkdir build
cd build

echo 正在编译项目...
echo.

REM 编译命令
cl /O2 /W4 /Fe:rle_packer.exe ..\rle_packer.cpp

if errorlevel 1 (
    echo.
    echo 编译失败
    pause
    exit /b 1
)

echo.
echo 编译成功!
echo.
echo 可执行文件已生成: build\rle_packer.exe

REM 复制可执行文件到根目录
copy rle_packer.exe ..\ > nul
if not errorlevel 1 (
    echo 可执行文件已复制到根目录
)

echo.
pause