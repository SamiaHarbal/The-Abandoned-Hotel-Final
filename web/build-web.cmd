@echo off
setlocal
pushd "%~dp0"
wsl.exe -d Ubuntu -- bash ./build.sh
set "BUILD_RESULT=%ERRORLEVEL%"
popd
if not "%BUILD_RESULT%"=="0" echo Echec compilation Web. Consulter le message WSL/Emscripten ci-dessus.
exit /b %BUILD_RESULT%
