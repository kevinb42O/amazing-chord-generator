# Amazing Chord Generator - GitHub Auto-Deploy Script
# Run this to push your code and trigger automatic builds!

Write-Host "Amazing Chord Generator - GitHub Deploy Script" -ForegroundColor Cyan
Write-Host "================================================" -ForegroundColor Cyan
Write-Host ""

# Check if git is installed
try {
    git --version | Out-Null
} catch {
    Write-Host "Git is not installed!" -ForegroundColor Red
    Write-Host "Download from: https://git-scm.com/download/win" -ForegroundColor Yellow
    Read-Host "Press Enter to exit"
    exit
}

Write-Host "Git is installed" -ForegroundColor Green
Write-Host ""

# Get GitHub username and repo name
Write-Host "Please enter your GitHub username:" -ForegroundColor Yellow
$username = Read-Host "Username"

Write-Host ""
Write-Host "Repository name (default: amazing-chord-generator):" -ForegroundColor Yellow
$repoName = Read-Host "Repo name (press Enter for default)"
if ([string]::IsNullOrWhiteSpace($repoName)) {
    $repoName = "amazing-chord-generator"
}

Write-Host ""
Write-Host "Setting up git repository..." -ForegroundColor Cyan

# Initialize git if not already initialized
if (-not (Test-Path ".git")) {
    git init
    Write-Host "Git repository initialized" -ForegroundColor Green
} else {
    Write-Host "Git repository already exists" -ForegroundColor Green
}

# Add all files
Write-Host "Adding files..." -ForegroundColor Cyan
git add .

# Create commit
Write-Host "Creating commit..." -ForegroundColor Cyan
git commit -m "Amazing Chord Generator VST - Initial commit"

# Set main branch
git branch -M main

# Add remote (check if already exists)
$remoteExists = git remote | Select-String -Pattern "origin"
if ($remoteExists) {
    Write-Host "Updating remote URL..." -ForegroundColor Cyan
    git remote set-url origin "https://github.com/$username/$repoName.git"
} else {
    Write-Host "Adding remote..." -ForegroundColor Cyan
    git remote add origin "https://github.com/$username/$repoName.git"
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Yellow
Write-Host "IMPORTANT: GitHub Repository Setup" -ForegroundColor Yellow
Write-Host "========================================" -ForegroundColor Yellow
Write-Host ""
Write-Host "Before pushing, make sure you:" -ForegroundColor White
Write-Host "1. Created a repository on GitHub named: $repoName" -ForegroundColor White
Write-Host "2. Repository URL: https://github.com/$username/$repoName" -ForegroundColor White
Write-Host ""
Write-Host "If you haven't created it yet:" -ForegroundColor Yellow
Write-Host "-> Go to: https://github.com/new" -ForegroundColor Cyan
Write-Host "-> Name: $repoName" -ForegroundColor Cyan
Write-Host "-> Click 'Create repository'" -ForegroundColor Cyan
Write-Host ""

$continue = Read-Host "Have you created the repository? (y/n)"
if ($continue -ne "y") {
    Write-Host ""
    Write-Host "No problem! Create the repository first, then run this script again." -ForegroundColor Yellow
    Write-Host "Repository URL: https://github.com/new" -ForegroundColor Cyan
    Read-Host "Press Enter to exit"
    exit
}

Write-Host ""
Write-Host "Pushing to GitHub..." -ForegroundColor Cyan
Write-Host "(You may need to enter your GitHub credentials)" -ForegroundColor Gray
Write-Host ""

# Push to GitHub
try {
    git push -u origin main
    
    Write-Host ""
    Write-Host "SUCCESS! Code pushed to GitHub!" -ForegroundColor Green
    Write-Host ""
    Write-Host "========================================" -ForegroundColor Green
    Write-Host "AUTOMATIC BUILD STARTED!" -ForegroundColor Green
    Write-Host "========================================" -ForegroundColor Green
    Write-Host ""
    Write-Host "Next steps:" -ForegroundColor White
    Write-Host "1. Go to: https://github.com/$username/$repoName/actions" -ForegroundColor Cyan
    Write-Host "2. Watch your VST being built automatically!" -ForegroundColor White
    Write-Host "3. Wait ~10 minutes for completion" -ForegroundColor White
    Write-Host "4. Download VST3 from 'Artifacts' section" -ForegroundColor White
    Write-Host "5. Copy to: C:\Program Files\Common Files\VST3\" -ForegroundColor White
    Write-Host "6. Load in FL Studio and make music!" -ForegroundColor White
    Write-Host ""
    Write-Host "Build Status: https://github.com/$username/$repoName/actions" -ForegroundColor Yellow
    Write-Host ""
    
    # Ask if user wants to open browser
    $openBrowser = Read-Host "Open GitHub Actions in browser? (y/n)"
    if ($openBrowser -eq "y") {
        Start-Process "https://github.com/$username/$repoName/actions"
    }
    
} catch {
    Write-Host ""
    Write-Host "Push failed!" -ForegroundColor Red
    Write-Host ""
    Write-Host "Common issues:" -ForegroundColor Yellow
    Write-Host "1. Repository doesn't exist -> Create it at https://github.com/new" -ForegroundColor White
    Write-Host "2. Authentication failed -> Need Personal Access Token" -ForegroundColor White
    Write-Host ""
    Write-Host "To use Personal Access Token:" -ForegroundColor Yellow
    Write-Host "-> Go to: https://github.com/settings/tokens" -ForegroundColor Cyan
    Write-Host "-> Click 'Generate new token (classic)'" -ForegroundColor Cyan
    Write-Host "-> Select: repo, workflow" -ForegroundColor Cyan
    Write-Host "-> Copy token and use as password when pushing" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "Error details:" -ForegroundColor Red
    Write-Host $_.Exception.Message -ForegroundColor Red
}

Write-Host ""
Read-Host "Press Enter to exit"
