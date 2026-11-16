@echo off
setlocal
pushd "%~dp0"
python serve.py
set "SERVER_RESULT=%ERRORLEVEL%"
popd
exit /b %SERVER_RESULT%
