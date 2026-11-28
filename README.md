# Bank Management System

A bank management application available in two versions:

- **Web version** (`bank_management_system.html`): runs in any browser, no installation needed.
- **Original desktop version** (`bank_management_system.cpp`): C++ with an SFML graphical interface.

Built for the STEM2Connect AI Hackathon 2026.

## Features
- Create, display, update and delete accounts
- Deposit and withdraw money
- Search accounts by account number or name
- Input validation for name, phone number, email and balance
- Automatic account numbers (ACC1001, ACC1002, ...)
- Data is saved between sessions

## How to run the web version
1. Download `index.html`.
2. Open it in any browser (Chrome, Edge, Firefox).

Accounts are stored in the browser's localStorage, so they stay available when you reopen the page on the same browser.

## How to run the original C++ version
Requirements: a C++ compiler, SFML 2.6.x, and a font file named `arial.ttf` placed next to the executable.

    g++ bank_management_system.cpp -o bank.exe -I<SFML>/include -L<SFML>/lib -lsfml-graphics -lsfml-window -lsfml-system

Copy the SFML DLLs from `<SFML>/bin` next to `bank.exe`, then run it. This version saves data to `accounts.txt`.

## What existed before the hackathon
The C++ desktop application with the SFML interface was built earlier as a university project.

## What changed during the hackathon
- Rebuilt the application as a web app (HTML, CSS, JavaScript) so it runs in any browser without setup
- Replaced text-file storage with browser localStorage
- Added a responsive layout and clearer validation messages

## AI tools used
- Claude (Anthropic) was used to help convert the C++ project into the HTML/JavaScript web version.
