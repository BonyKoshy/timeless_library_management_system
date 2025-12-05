# 📚 Timeless Library Manager Pro (v2.0)

> **"Code that survives time."** — A professional-grade Library Management System designed to run identically on 1990s MS-DOS (Turbo C) and 2026 Modern Hardware (Windows 11, Linux, macOS).

![Version](https://img.shields.io/badge/version-2.0-blue.svg)
![Language](https://img.shields.io/badge/language-ANSI%20C%20(C89)-green.svg)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20DOS-lightgrey.svg)

## 📖 Overview

The **Timeless Library Manager** is a console-based application written in strict **ANSI C (C89)**. It uses a custom "System Abstraction Layer" to detect the operating system at compile-time and adjust its behavior (screen clearing, input masking, sleep functions) accordingly.

It features a robust binary database system, role-based security, session management, and "smart" reporting features.

## ✨ Key Features

### 🛡️ Security & Architecture
* **Time-Travel Engine:** Compiles on Turbo C (1990) and GCC/Clang (2026) without code changes.
* **Role-Based Access Control (RBAC):** Distinct menus and permissions for **Admins** vs. **Librarians**.
* **Encrypted Storage:** User passwords and sensitive data are obfuscated in `USERS.DAT`.
* **Session Timeout:** Auto-logouts inactive users after 5 minutes (300s) of inactivity.
* **Re-Authentication:** Prompts for password confirmation before sensitive actions (Delete, Config Change).

### 📚 Core Modules
* **Book Management:** Add, View, Soft Delete, and Search (Case-Insensitive).
* **Member Management:** Add, View, Soft Delete, and Detailed History.
* **Circulation:** Issue and Return books with stock validation and duplicate issue prevention.

### 🧠 Smart Logic
* **Intelligent Recommendations:** Suggests books to members based on their reading history (favorite category).
* **Automated Fines:** Calculates overdue fines based on customizable configuration.
* **Configuration:** Adjust fine amounts, issue limits, and due durations via the Admin panel.

### 📊 Reporting
* **Activity Logging:** Tracks every login, issue, return, and error in `ACTIVITY.LOG`.
* **Overdue Reports:** Lists all members with late books and calculated fines.
* **Dashboard:** Real-time metrics on login (Total Books, Members, Active Issues, Overdue).

---

## 🛠️ Installation & Compilation

### 1. Windows (Modern)
You need a C compiler like GCC (MinGW) or Visual Studio.
**Using GCC (Command Line):**
```powershell
gcc timeless.c -o LibraryManager.exe
.\LibraryManager.exe
```

### 2. Linux / macOS
**Compile:**
```bash
gcc timeless.c -o library_app
```
**Run:**
```bash
./library_app
```

### 3. MS-DOS (Turbo C / Borland C++)
1. Open the source file in the Turbo C IDE.
2. Go to **Options > Compiler > Code Generation** and ensure "Unsigned Characters" is default.
3. Press `Ctrl + F9` to Run.

## 🚀 Usage Guide

### First Run
When you run the application for the first time, it will automatically generate the necessary database files (`.DAT`).

**Default Admin Credentials:**
* **Username:** `admin`
* **Password:** `admin123`

### Navigation
* Use **Number Keys** to select menu options.
* Enter `0` to go back to the previous menu.
* Enter `0` at the Login screen to Exit.

### Admin Setup
1. Log in as admin.
2. Go to **Admin & Reports > Config**.
3. Set your desired **Fine per Day** and **Max Issue Limit**.
4. Go to **User Manager** to create accounts for Librarians.

## 📂 File Structure

| File | Description |
|------|-------------|
| `timeless.c` | Main source code. |
| `BOOKS.DAT` | Binary database for book records. |
| `MEMBERS.DAT` | Binary database for library members. |
| `ISSUES.DAT` | Binary database for active/returned issues. |
| `USERS.DAT` | Encrypted user credentials. |
| `CONFIG.DAT` | System settings (Fines, Limits). |
| `ACTIVITY.LOG` | Human-readable text log of all events. |

## ⚠️ Troubleshooting

**"Session Timed Out" immediately?**
Ensure your system clock is accurate.

**"Database Missing"?**
The program auto-creates files, but check folder write permissions.

**Issues.dat Binary Error?**
If upgrading from v1.0, delete old `.DAT` files as the structure has changed.

**Author:** BonyKoshy

> **Note on "Windows Privilege":** If the user installs it in `C:\Program Files`, Windows might block the app from creating `BOOKS.DAT`. Advise users to extract the folder to their Documents or Desktop, where the app has full permission to create its database files without needing "Run as Administrator."