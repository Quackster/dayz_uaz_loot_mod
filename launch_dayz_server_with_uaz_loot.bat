@echo off
setlocal EnableExtensions EnableDelayedExpansion

rem Launch DayZ Server with UAZ Military Loot without copying the mod into the server directory.
rem Edit these values only if your Steam install or server config lives somewhere else.
set "SERVER_DIR=C:\Program Files (x86)\Steam\steamapps\common\DayZServer"
set "SERVER_EXE=%SERVER_DIR%\DayZServer_x64.exe"
set "SERVER_CONFIG=serverDZ.cfg"
set "PORT=2302"
set "ENABLE_UAZ_MOD=1"

set "SOURCE_DIR=%~dp0"
set "PACK_SOURCE=%SOURCE_DIR%build\UAZMilitaryLoot"
set "BUILD_ROOT=%SOURCE_DIR%@UAZMilitaryLoot"
set "ADDONS_DIR=%BUILD_ROOT%\Addons"
set "PBO_FILE=%ADDONS_DIR%\UAZMilitaryLoot.pbo"
set "PROFILE_DIR=%SOURCE_DIR%profiles"

set "FILEBANK=C:\Program Files (x86)\Steam\steamapps\common\DayZ Tools\Bin\PboUtils\FileBank.exe"
set "ADDON_BUILDER=C:\Program Files (x86)\Steam\steamapps\common\DayZ Tools\Bin\AddonBuilder\AddonBuilder.exe"
set "STEAM_EXE=C:\Program Files (x86)\Steam\steam.exe"

if not exist "%FILEBANK%" (
	for %%I in (
		"C:\Program Files (x86)\Steam\steamapps\common\DayZ Tools\Bin\PboUtils\FileBank.exe"
		"C:\Program Files\Steam\steamapps\common\DayZ Tools\Bin\PboUtils\FileBank.exe"
		"D:\SteamLibrary\steamapps\common\DayZ Tools\Bin\PboUtils\FileBank.exe"
		"E:\SteamLibrary\steamapps\common\DayZ Tools\Bin\PboUtils\FileBank.exe"
	) do (
		if exist "%%~I" set "FILEBANK=%%~I"
	)
)

if not exist "%FILEBANK%" if not exist "%ADDON_BUILDER%" (
	for %%I in (
		"C:\Program Files (x86)\Steam\steamapps\common\DayZ Tools\Bin\AddonBuilder\AddonBuilder.exe"
		"C:\Program Files\Steam\steamapps\common\DayZ Tools\Bin\AddonBuilder\AddonBuilder.exe"
		"D:\SteamLibrary\steamapps\common\DayZ Tools\Bin\AddonBuilder\AddonBuilder.exe"
		"E:\SteamLibrary\steamapps\common\DayZ Tools\Bin\AddonBuilder\AddonBuilder.exe"
	) do (
		if exist "%%~I" set "ADDON_BUILDER=%%~I"
	)
)

if not exist "%SERVER_EXE%" (
	echo DayZ server executable was not found:
	echo "%SERVER_EXE%"
	echo.
	echo Open this .bat in a text editor and update SERVER_DIR.
	pause
	exit /b 1
)

tasklist /FI "IMAGENAME eq DayZServer_x64.exe" 2>nul | find /I "DayZServer_x64.exe" >nul
if not errorlevel 1 (
	echo DayZServer_x64.exe is already running.
	echo.
	echo Close the existing server window or stop it in Task Manager before launching another server on port %PORT%.
	echo.
	set /P "STOP_OLD=Stop existing DayZServer_x64.exe processes now? [Y/N] "
	if /I "!STOP_OLD!"=="Y" (
		taskkill /F /IM DayZServer_x64.exe
	) else (
		pause
		exit /b 1
	)
)

if not exist "%ADDONS_DIR%" mkdir "%ADDONS_DIR%"
if not exist "%PROFILE_DIR%" mkdir "%PROFILE_DIR%"
if exist "%ADDONS_DIR%\UAZMilitaryLoot" rmdir /S /Q "%ADDONS_DIR%\UAZMilitaryLoot"
if exist "%ADDONS_DIR%\UAZMilitaryLoot.txt" del /F /Q "%ADDONS_DIR%\UAZMilitaryLoot.txt"
copy /Y "%SOURCE_DIR%mod.cpp" "%BUILD_ROOT%\mod.cpp" >nul

if exist "%FILEBANK%" (
	if exist "%PBO_FILE%" del /F /Q "%PBO_FILE%"
	if exist "%PACK_SOURCE%" rmdir /S /Q "%PACK_SOURCE%"
	mkdir "%PACK_SOURCE%"
	copy /Y "%SOURCE_DIR%config.cpp" "%PACK_SOURCE%\config.cpp" >nul
	copy /Y "%SOURCE_DIR%$PBOPREFIX$" "%PACK_SOURCE%\$PBOPREFIX$" >nul
	robocopy "%SOURCE_DIR%scripts" "%PACK_SOURCE%\scripts" /E /NFL /NDL /NJH /NJS /NC /NS /NP >nul
	if errorlevel 8 (
		echo Failed to stage scripts for packing.
		pause
		exit /b 1
	)

	echo Building UAZMilitaryLoot.pbo in:
	echo "%ADDONS_DIR%"
	"%FILEBANK%" -property prefix=UAZMilitaryLoot -dst "%ADDONS_DIR%" "%PACK_SOURCE%"
	if errorlevel 1 (
		echo.
		echo FileBank failed. Check the output above.
		pause
		exit /b 1
	)
	if not exist "%PBO_FILE%" (
		echo.
		echo FileBank finished, but the expected PBO was not created:
		echo "%PBO_FILE%"
		pause
		exit /b 1
	)
) else if exist "%ADDON_BUILDER%" (
	if exist "%PBO_FILE%" del /F /Q "%PBO_FILE%"
	if exist "%PACK_SOURCE%" rmdir /S /Q "%PACK_SOURCE%"
	mkdir "%PACK_SOURCE%"
	copy /Y "%SOURCE_DIR%config.cpp" "%PACK_SOURCE%\config.cpp" >nul
	copy /Y "%SOURCE_DIR%$PBOPREFIX$" "%PACK_SOURCE%\$PBOPREFIX$" >nul
	robocopy "%SOURCE_DIR%scripts" "%PACK_SOURCE%\scripts" /E /NFL /NDL /NJH /NJS /NC /NS /NP >nul
	if errorlevel 8 (
		echo Failed to stage scripts for packing.
		pause
		exit /b 1
	)

	echo Building UAZMilitaryLoot.pbo in:
	echo "%ADDONS_DIR%"
	"%ADDON_BUILDER%" "%PACK_SOURCE%" "%ADDONS_DIR%" -packonly -clear
	if errorlevel 1 (
		echo.
		echo Addon Builder failed. Check the output above.
		pause
		exit /b 1
	)
	if not exist "%PBO_FILE%" (
		echo.
		echo Addon Builder finished, but the expected PBO was not created:
		echo "%PBO_FILE%"
		pause
		exit /b 1
	)
) else if not exist "%PBO_FILE%" (
	echo UAZMilitaryLoot.pbo was not found:
	echo "%PBO_FILE%"
	echo.
	echo DayZ Tools PBO packers were not found at:
	echo "%FILEBANK%"
	echo "%ADDON_BUILDER%"
	echo.
	echo DayZ needs the mod packed as a PBO before the server can load it.
	echo This script will keep the mod outside your server directory, but it still needs DayZ Tools once.
	echo.
	echo Install DayZ Tools from Steam, then run this .bat again.
	echo Or manually pack this folder into:
	echo "%PBO_FILE%"
	echo.
	if exist "%STEAM_EXE%" (
		set /P "INSTALL_TOOLS=Open Steam to install DayZ Tools now? [Y/N] "
		if /I "!INSTALL_TOOLS!"=="Y" (
			start "" "%STEAM_EXE%" steam://install/830640
		)
	) else (
		echo Steam was not found at:
		echo "%STEAM_EXE%"
		echo Search Steam for "DayZ Tools" and install it from your Library tools list.
		echo.
	)
	pause
	exit /b 1
)

if not exist "%SERVER_DIR%\%SERVER_CONFIG%" (
	echo Warning: server config was not found:
	echo "%SERVER_DIR%\%SERVER_CONFIG%"
	echo The server will still be launched, but you may need to update SERVER_CONFIG.
	echo.
)

echo Launching DayZ Server from:
echo "%SERVER_DIR%"
echo.
echo Loading server-side mod from:
echo "%BUILD_ROOT%"
echo.

set "SERVER_MOD_ARG="
if "%ENABLE_UAZ_MOD%"=="1" set "SERVER_MOD_ARG=-serverMod=%BUILD_ROOT%"

echo.
title DayZ Server - UAZ Military Loot
echo Starting DayZServer_x64.exe in this visible window.
echo The server process is launched from inside the DayZServer folder.
echo.

pushd "%SERVER_DIR%"
if "%ENABLE_UAZ_MOD%"=="1" (
	"DayZServer_x64.exe" "-config=%SERVER_CONFIG%" "-port=%PORT%" "-profiles=%PROFILE_DIR%" "-serverMod=%BUILD_ROOT%" "-BEpath=battleye" "-dologs" "-adminlog" "-netlog" "-freezecheck"
) else (
	"DayZServer_x64.exe" "-config=%SERVER_CONFIG%" "-port=%PORT%" "-profiles=%PROFILE_DIR%" "-BEpath=battleye" "-dologs" "-adminlog" "-netlog" "-freezecheck"
)
set "EXIT_CODE=%ERRORLEVEL%"
popd

echo DayZ Server exited with code %EXIT_CODE%.
echo.
echo Manual command to test from "%SERVER_DIR%":
if "%ENABLE_UAZ_MOD%"=="1" echo DayZServer_x64.exe "-config=%SERVER_CONFIG%" "-port=%PORT%" "-profiles=%PROFILE_DIR%" "-serverMod=%BUILD_ROOT%" "-BEpath=battleye" "-dologs" "-adminlog" "-netlog" "-freezecheck"
if not "%ENABLE_UAZ_MOD%"=="1" echo DayZServer_x64.exe "-config=%SERVER_CONFIG%" "-port=%PORT%" "-profiles=%PROFILE_DIR%" "-BEpath=battleye" "-dologs" "-adminlog" "-netlog" "-freezecheck"
pause
exit /b %EXIT_CODE%
