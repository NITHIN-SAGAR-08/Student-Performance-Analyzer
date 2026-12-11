# Student Performance Analyzer

A menu-driven C application for recording and analysing student marks. This project is prepared as an Introduction to C Programming project aligned with the supplied VTU 2025 Scheme project report.

## Features

- Add up to 50 student records
- Store a student ID, name and marks in five subjects
- Validate marks from 0 to 100
- Calculate total, average and demonstration grade
- Display individual and all student reports
- Search using student ID
- Identify the class topper and calculate subject-wise averages
- Display rule-based study suggestions

## Project structure

```text
Student-Performance-Analyzer/
├── src/
│   ├── main.c
│   ├── student.c
│   ├── calculations.c
│   ├── reports.c
│   └── analysis.c
├── include/
│   ├── student.h
│   ├── calculations.h
│   ├── reports.h
│   └── analysis.h
├── data/
├── docs/
│   └── project-report.pdf
├── .gitignore
├── Makefile
└── README.md
```

## Requirements

- Windows, Linux or macOS
- GCC compiler
- Visual Studio Code (recommended) with Microsoft's C/C++ extension

## Compile on Windows (PowerShell terminal)

Run this command from the project root:

```powershell
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/main.c src/student.c src/calculations.c src/reports.c src/analysis.c -o StudentPerformanceAnalyzer.exe
```

Run the program:

```powershell
.\StudentPerformanceAnalyzer.exe
```

## Compile on Linux / macOS

```bash
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/main.c src/student.c src/calculations.c src/reports.c src/analysis.c -o StudentPerformanceAnalyzer
./StudentPerformanceAnalyzer
```

## GitHub upload

Create an empty repository on GitHub. Then run these commands in the VS Code terminal from this project folder (replace the URL with your own repository URL):

```bash
git init
git add .
git commit -m "Initial Student Performance Analyzer project"
git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/Student-Performance-Analyzer.git
git push -u origin main
```

If GitHub asks you to authenticate, complete the browser sign-in and authorize Git Credential Manager.

## Demonstration grading rules

| Grade | Average |
|---|---:|
| A | 90 and above |
| B | 75 to below 90 |
| C | 60 to below 75 |
| D | 40 to below 60 |
| F | Below 40 |

A subject mark below 60 triggers an improvement suggestion; below 40 is prioritised. These are demonstration rules from the project report, not official VTU grading rules. Confirm the grading criteria with your faculty before submission.

## Important limitation

Student records are held in memory while the program is running. They are cleared when the program exits. Permanent file storage is not included in this version, matching the scope described in the supplied project report.

## Subject names

The five example subjects are defined in `src/student.c`. Update them if your faculty requires a different subject list.


## Open the browser dashboard locally

This repository now includes a browser-based interface in `index.html`, `css/` and `js/`.

**Important:** A web browser does not execute C source files directly. The browser dashboard is implemented with HTML, CSS and JavaScript, while the modular C console program remains in `src/` for the C programming coursework. The dashboard stores its demo records in the browser's local storage; it does not call the C executable.

### Option A: VS Code Live Server (recommended)

1. Open this project folder in VS Code.
2. Open Extensions (`Ctrl+Shift+X`).
3. Search for **Live Server** by Ritwick Dey and install it.
4. Open `index.html` in the Explorer.
5. Right-click inside the editor and choose **Open with Live Server**.
6. Your browser should open at an address similar to `http://127.0.0.1:5500/`.

### Option B: Python local server

If Python is installed, open the terminal in the project root and run:

```powershell
python -m http.server 8000
```

Then open `http://localhost:8000` in your browser. Stop the server with `Ctrl+C`.

### Browser dashboard notes

- Add records, search records and delete records.
- Dashboard metrics and subject averages update automatically.
- Records remain in the same browser profile using local storage.
- Clearing browser site data may remove these demo records.
- This is a local demonstration interface, not a deployed public website or a C-to-web integration.
