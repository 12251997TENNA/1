@echo off
chcp 65001 >nul
title Amalgam 简体中文 - ReleaseFreetypeAVX2 x64 编译
where msbuild >nul 2>nul
if errorlevel 1 (
  echo [错误] 找不到 MSBuild。请安装 Visual Studio 2022，并勾选“使用 C++ 的桌面开发”和 Windows SDK。
  echo 然后从“x64 Native Tools Command Prompt for VS 2022”运行本脚本。
  pause
  exit /b 1
)
msbuild "%~dp0Amalgam.sln" /m /p:Configuration=ReleaseFreetypeAVX2 /p:Platform=x64 /p:WindowsTargetPlatformVersion=10.0
if errorlevel 1 (
  echo.
  echo [失败] 编译出错。请把上方完整错误信息发给我。
  pause
  exit /b 1
)
echo.
echo [成功] 编译完成。请在 Amalgam 项目的 x64 ReleaseFreetypeAVX2 输出目录中查找 DLL。
pause
