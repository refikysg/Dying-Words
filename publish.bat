@echo off
@REM One-time setup: commits everything and creates the GitHub repo.
@REM
@REM Prereq: the GitHub CLI, logged in once with "gh auth login".
@REM         (winget install --id GitHub.cli   then   gh auth login)
@REM
@REM Usage:
@REM    publish.bat                    -> creates "Dying-Words", public
@REM    publish.bat private            -> creates it private instead
@REM    publish.bat public MyRepoName  -> custom repo name

setlocal EnableExtensions
cd /d "%~dp0"

set "VISIBILITY=%~1"
if "%VISIBILITY%"=="" set "VISIBILITY=public"
set "REPONAME=%~2"
if "%REPONAME%"=="" set "REPONAME=Dying-Words"

where gh >nul 2>nul
if errorlevel 1 (
    echo [ERROR] GitHub CLI not found.
    echo         Install it with:  winget install --id GitHub.cli
    echo         Then log in once: gh auth login
    goto :fail
)

gh auth status >nul 2>nul
if errorlevel 1 (
    echo [ERROR] Not logged in to GitHub.
    echo         Run:  gh auth login
    goto :fail
)

if not exist ".git" (
    echo [1/3] Initialising repository...
    git init -b main >nul || goto :fail
) else (
    echo [1/3] Repository already initialised.
)

echo [2/3] Staging files...
git add -A || goto :fail
git -c user.useConfigOnly=true commit -m "Dying Words: mask/outfit disguise plugin for RDR2" >nul 2>nul
if errorlevel 1 (
    echo       Nothing new to commit ^(or commit failed^).
)

echo [3/3] Creating GitHub repo "%REPONAME%" (%VISIBILITY%)...
gh repo create "%REPONAME%" --%VISIBILITY% --source=. --remote=origin --push || goto :fail

echo.
echo [OK] Published.
gh repo view --json url -q .url
exit /b 0

:fail
echo.
echo [FAILED] Nothing was published.
exit /b 1
