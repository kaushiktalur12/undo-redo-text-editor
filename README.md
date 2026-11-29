Undo-Redo Text Editor

A lightweight Windows text editor written in C using the native Win32 API. It demonstrates how a stack data structure can power undo and redo in a real GUI application.

Features
Create, open, and save plain text (.txt) files
Undo and redo (up to 100 steps) backed by two stacks
View the list of files saved in the SavedFiles folder
Keyboard shortcuts for common actions
Status bar showing the last action and the current file
Resizable window; cursor position preserved across undo/redo
Handles both \n and \r\n line endings when opening files
Keyboard Shortcuts
Shortcut	Action
Ctrl + N	New file
Ctrl + O	Open file
Ctrl + S	Save file
Ctrl + Z	Undo
Ctrl + Y	Redo
How Undo/Redo Works

The editor keeps two stacks of text snapshots:

Undo stack: each time the text changes, the previous version is pushed here.
Redo stack: when you undo, the current text is pushed here so you can redo it.

Making a new edit after an undo clears the redo stack, like in most editors. Each stack holds at most 100 snapshots; when full, the oldest one is discarded.

Requirements
Windows 10 / 11
A C compiler: MinGW-w64 (GCC) or MSVC
(Optional) VS Code to edit and run from its terminal
How to Build and Run
Step 1: Clone the repository
bash
git clone https://github.com/<your-username>/undo-redo-text-editor.git
cd undo-redo-text-editor
Step 2: Compile

Open a terminal (PowerShell or the VS Code terminal) in the project folder.

MinGW (GCC):

bash
gcc main.c -o UndoRedoEditor.exe -mwindows -lcomdlg32

MSVC (Developer Command Prompt):

bash
cl main.c user32.lib gdi32.lib comdlg32.lib /link /SUBSYSTEM:WINDOWS /OUT:UndoRedoEditor.exe
Step 3: Run
bash
.\UndoRedoEditor.exe

The editor window opens. A SavedFiles folder is created automatically next to the executable.

How to Use (with Screenshots)
1. Main window

When the program starts you get an empty editor with a status bar showing Status: Ready | File: Untitled.

Main window

2. Run from VS Code

You can compile and run directly from the VS Code terminal. The editor opens as a separate window.

Running from VS Code

3. Type some text

Start typing in the editing area. The status bar changes to Text modified and every change is recorded in the undo stack.

Typing text

4. File menu

The File menu has New, Open, Save, View Saved Files, and Exit.

File menu

5. Edit menu

The Edit menu has Undo (Ctrl+Z) and Redo (Ctrl+Y).

Edit menu

6. Undo

Press Ctrl+Z (or Edit → Undo) to go back to the previous version of the text. The status bar shows Undo successful. If there is nothing left to undo or redo, you will see Nothing to undo / Nothing to redo.

Undo

7. Save a file

Press Ctrl+S (or File → Save). The Save As dialog opens in the SavedFiles folder. Enter a file name and click Save.

Save dialog

8. View saved files

Choose File → View Saved Files to see a list of every .txt file in the SavedFiles folder. After saving, the status bar shows the full path of the current file.

Saved files list

Project Structure
.
├── main.c              # Full source code
├── README.md
├── screenshots/        # Images used in this README
│   ├── 01-main-window.png
│   ├── 02-vscode-run.png
│   ├── 03-typing-text.png
│   ├── 04-file-menu.png
│   ├── 05-edit-menu.png
│   ├── 06-undo.png
│   ├── 07-save-dialog.png
│   └── 08-view-saved-files.png
└── SavedFiles/         # Created automatically when saving files
Limitations
Maximum document size is 100,000 characters
Undo history is capped at 100 steps
ANSI text only (no Unicode support yet)
Undo stores full-text snapshots, which is simple but memory-heavy for large files
Possible Improvements
Unicode (UTF-8 / UTF-16) support
Store diffs instead of full snapshots
Unsaved-changes warning on exit
Find and replace
Font and word-wrap options
License

This project is released under the MIT License. Feel free to use and modify it.
