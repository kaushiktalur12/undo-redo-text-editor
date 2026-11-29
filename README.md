# 📝 Undo-Redo Text Editor

A lightweight Windows desktop text editor built in C using the Win32 API. It uses the **stack data structure** to provide undo and redo, and lets users create, open, save, and manage plain text files through a simple graphical interface.

## 📌 Overview

Undo-Redo Text Editor is a GUI application developed as an academic Data Structures project. It shows how stacks work in a real application. Every change to the text is recorded as a snapshot. One stack stores earlier versions (undo) and another stores undone versions (redo), so users can move backward and forward through their edits.

The project shows how a core data structure can be used in everyday software, with a native Windows interface and file handling.

## ✨ Features

- 📄 Create, open, and save `.txt` files
- ↩️ Undo (Ctrl+Z) and ↪️ Redo (Ctrl+Y), up to 100 steps
- 📂 View all saved files from the `SavedFiles` folder
- ⌨️ Keyboard shortcuts for common actions
  - Ctrl+N: New
  - Ctrl+O: Open
  - Ctrl+S: Save
  - Ctrl+Z: Undo
  - Ctrl+Y: Redo
- 📊 Status bar showing the last action and current file
- 🖥️ Resizable window with auto-adjusting layout
- 🎯 Cursor position preserved after undo/redo
- 🔄 Handles both `\n` and `\r\n` line endings
- 🛡️ Memory-safe stack handling with error messages

## 🛠️ Tech Stack

**Language**
- C

**GUI**
- Win32 API (Windows.h)
- Common Dialogs (commdlg.h)

**Data Structure**
- Stack (array-based, dynamically allocated strings)

**Tools**
- GCC (MinGW-w64) / MSVC
- Visual Studio Code
- Git & GitHub

## 📂 Project Structure

```
Undo-Redo-Text-Editor/
│
├── main.c
├── README.md
├── .gitignore
│
├── screenshots/
│   ├── 01-main-window.png
│   ├── 02-vscode-run.png
│   ├── 03-typing-text.png
│   ├── 04-file-menu.png
│   ├── 05-edit-menu.png
│   ├── 06-undo.png
│   ├── 07-save-dialog.png
│   └── 08-view-saved-files.png
│
└── SavedFiles/        (created automatically)
```

## ⚙️ Requirements

**Hardware**
- Any PC that runs Windows 10 / 11
- 2GB RAM or above
- 10MB free storage

**Software**
- Windows 10 / 11
- GCC (MinGW-w64) or MSVC compiler
- VS Code (optional)
- Git (optional)

## 🚀 Installation

**Clone the repository**

```bash
git clone https://github.com/your-username/Undo-Redo-Text-Editor.git
```

**Move into the project folder**

```bash
cd Undo-Redo-Text-Editor
```

**Compile the program**

MinGW (GCC):

```bash
gcc main.c -o UndoRedoEditor.exe -mwindows -lcomdlg32
```

MSVC (Developer Command Prompt):

```bash
cl main.c user32.lib gdi32.lib comdlg32.lib /link /SUBSYSTEM:WINDOWS /OUT:UndoRedoEditor.exe
```

**Run the application**

```bash
.\UndoRedoEditor.exe
```

A `SavedFiles` folder is created automatically on first run.

## 💻 How to Use

**Step 1**

Run `UndoRedoEditor.exe`. The editor opens with an empty document.

**Step 2**

Type text in the editing area. The status bar shows `Text modified`.

**Step 3**

Use the **Edit** menu or shortcuts:
- Undo: Ctrl+Z
- Redo: Ctrl+Y

**Step 4**

Save your work with **File → Save** (Ctrl+S). Choose a file name in the Save As dialog.

**Step 5**

Open an existing file with **File → Open** (Ctrl+O).

**Step 6**

See all saved files with **File → View Saved Files**.

**Step 7**

Start a fresh document with **File → New** (Ctrl+N), or close the program with **File → Exit**.

## 🧠 How Undo/Redo Works

The editor keeps two stacks of text snapshots.

| Stack | Purpose |
|-------|---------|
| **Undo Stack** | Stores the previous version every time the text changes |
| **Redo Stack** | Stores the current version when you undo, so you can redo it |

**Rules**
1. A new edit pushes the previous text onto the Undo Stack.
2. Undo pops the Undo Stack and pushes the current text onto the Redo Stack.
3. Redo pops the Redo Stack and pushes the current text onto the Undo Stack.
4. Making a new edit after an undo clears the Redo Stack.
5. Each stack holds at most 100 snapshots. The oldest is discarded when full.

## 📊 Modules

- Stack Implementation (push, pop, clear)
- Undo / Redo Manager
- Text Change Detection
- File Handling (New, Open, Save)
- Saved Files Viewer
- Menu and Keyboard Shortcut Handler
- Status Bar Updates
- Window Resizing

## 📸 Screenshots

### Main Window
![Main window](screenshots/01-main-window.png)

### Running from VS Code
![Running from VS Code](screenshots/02-vscode-run.png)

### Typing Text
![Typing text](screenshots/03-typing-text.png)

### File Menu
![File menu](screenshots/04-file-menu.png)

### Edit Menu
![Edit menu](screenshots/05-edit-menu.png)

### Undo Operation
![Undo](screenshots/06-undo.png)

### Save File Dialog
![Save dialog](screenshots/07-save-dialog.png)

### View Saved Files
![Saved files list](screenshots/08-view-saved-files.png)

## 🎯 Objectives

- Demonstrate the practical use of the stack data structure.
- Implement undo and redo like a real text editor.
- Build a native Windows GUI using the Win32 API.
- Practice dynamic memory management in C.
- Provide simple and reliable file handling.

## ⚠️ Limitations

- Maximum document size is 100,000 characters.
- Undo history is limited to 100 steps.
- ANSI text only (no Unicode support yet).
- Full-text snapshots use more memory for large files.
- Windows only.

## 🚧 Future Enhancements

- Unicode (UTF-8 / UTF-16) support
- Store only changes (diffs) instead of full snapshots
- Unsaved-changes warning on exit
- Find and Replace
- Cut, Copy, and Paste menu options
- Font and word-wrap settings
- Multiple tabs
- Dark mode

## 📚 References

- Microsoft Win32 API Documentation
- C Programming Language Documentation
- Data Structures: Stack Concepts
- MinGW-w64 Documentation
- Git and GitHub Documentation

## 📄 License

This project was developed for academic and educational purposes. You are free to use and modify it for learning and research with proper attribution.
