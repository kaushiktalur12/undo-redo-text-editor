#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <commdlg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STACK 100
#define MAX_TEXT 100000

#define ID_EDIT 1
#define ID_STATUS 2

#define ID_NEW 101
#define ID_OPEN 102
#define ID_SAVE 103
#define ID_VIEW 104
#define ID_UNDO 105
#define ID_REDO 106
#define ID_EXIT 107

HWND hwndMain;
HWND hwndEdit;
HWND hwndStatus;

char currentFile[MAX_PATH] = "Untitled";
char *lastText = NULL;

int suppressChange = 0;

/* STACK STRUCTURE */

struct Stack
{
    char *data[MAX_STACK];
    int top;
};

struct Stack undoStack = {{0}, -1};
struct Stack redoStack = {{0}, -1};

/* DUPLICATE STRING */

char *duplicateText(const char *text)
{
    char *copy;

    if (text == NULL)
        return NULL;

    copy = (char *)malloc(strlen(text) + 1);

    if (copy != NULL)
        strcpy(copy, text);

    return copy;
}

/* PUSH FUNCTION (stores a copy) */

int push(struct Stack *s, const char *text)
{
    int i;
    char *copy;

    if (s == NULL || text == NULL)
        return 0;

    copy = duplicateText(text);

    if (copy == NULL)
        return 0;

    if (s->top == MAX_STACK - 1)
    {
        free(s->data[0]);

        for (i = 0; i < MAX_STACK - 1; i++)
            s->data[i] = s->data[i + 1];

        s->top--;
    }

    s->data[++s->top] = copy;

    return 1;
}

/* POP FUNCTION (caller must free) */

char *pop(struct Stack *s)
{
    if (s == NULL || s->top == -1)
        return NULL;

    return s->data[s->top--];
}

/* CLEAR STACK */

void clearStack(struct Stack *s)
{
    char *item;

    while ((item = pop(s)) != NULL)
        free(item);
}

/* GET CURRENT TEXT (caller must free) */

char *getText(void)
{
    int length;
    char *text;

    length = GetWindowTextLengthA(hwndEdit);

    text = (char *)malloc((size_t)length + 1);

    if (text == NULL)
        return NULL;

    GetWindowTextA(hwndEdit, text, length + 1);

    return text;
}

/* UPDATE STATUS */

void updateStatus(const char *message)
{
    char status[MAX_PATH + 100];

    snprintf(
        status,
        sizeof(status),
        "Status: %s | File: %s",
        message,
        currentFile);

    SetWindowTextA(hwndStatus, status);
}

/* APPLY TEXT TO EDIT CONTROL */

int applyText(const char *text)
{
    char *copy;
    DWORD selStart, selEnd;
    int textLength;

    /* Save cursor position */
    SendMessageA(hwndEdit, EM_GETSEL,
                 (WPARAM)&selStart, (LPARAM)&selEnd);

    copy = duplicateText(text);

    if (copy == NULL)
        return 0;

    suppressChange = 1;
    SetWindowTextA(hwndEdit, text);
    suppressChange = 0;

    /* Restore cursor position */
    textLength = GetWindowTextLengthA(hwndEdit);

    if (selStart > (DWORD)textLength)
        selStart = textLength;

    if (selEnd > (DWORD)textLength)
        selEnd = textLength;

    SendMessageA(hwndEdit, EM_SETSEL,
                 (WPARAM)selStart, (LPARAM)selEnd);

    free(lastText);
    lastText = copy;

    return 1;
}
/* NEW DOCUMENT */

void setNewDocument(const char *text)
{
    clearStack(&undoStack);
    clearStack(&redoStack);

    applyText(text);
}

/* NEW FILE */

void newFile(void)
{
    int answer;

    answer = MessageBoxA(
        hwndMain,
        "Do you want to create a new file?",
        "New File",
        MB_YESNO | MB_ICONQUESTION);

    if (answer == IDYES)
    {
        setNewDocument("");

        strcpy(currentFile, "Untitled");

        updateStatus("New file created");
    }
}

/* UNDO FUNCTION */

void undo(void)
{
    char *current;
    char *previous;

    current = getText();

    if (current == NULL)
        return;

    previous = pop(&undoStack);

    if (previous == NULL)
    {
        free(current);
        updateStatus("Nothing to undo");
        return;
    }

    if (!push(&redoStack, current))
    {
        /* put it back (push makes its own copy) */
        push(&undoStack, previous);

        free(previous);
        free(current);

        updateStatus("Memory error");
        return;
    }

    if (!applyText(previous))
    {
        free(previous);
        free(current);

        updateStatus("Memory error");
        return;
    }

    free(previous);
    free(current);

    updateStatus("Undo successful");
}

/* REDO FUNCTION */

void redo(void)
{
    char *current;
    char *next;

    current = getText();

    if (current == NULL)
        return;

    next = pop(&redoStack);

    if (next == NULL)
    {
        free(current);
        updateStatus("Nothing to redo");
        return;
    }

    if (!push(&undoStack, current))
    {
        push(&redoStack, next);

        free(next);
        free(current);

        updateStatus("Memory error");
        return;
    }

    if (!applyText(next))
    {
        free(next);
        free(current);

        updateStatus("Memory error");
        return;
    }

    free(next);
    free(current);

    updateStatus("Redo successful");
}

/* SAVE FILE */

void saveFile(void)
{
    OPENFILENAMEA ofn;

    char filename[MAX_PATH] = "document.txt";

    char *text;

    FILE *fp;

    CreateDirectoryA("SavedFiles", NULL);

    ZeroMemory(&ofn, sizeof(ofn));

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwndMain;
    ofn.lpstrFilter =
        "Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = "txt";
    ofn.lpstrInitialDir = "SavedFiles";
    ofn.Flags =
        OFN_OVERWRITEPROMPT |
        OFN_PATHMUSTEXIST |
        OFN_NOCHANGEDIR;

    if (!GetSaveFileNameA(&ofn))
        return;

    text = getText();

    if (text == NULL)
        return;

    /* "wb" because the edit control already uses \r\n */
    fp = fopen(filename, "wb");

    if (fp == NULL)
    {
        free(text);

        MessageBoxA(
            hwndMain,
            "Unable to save the file.",
            "Save Error",
            MB_OK | MB_ICONERROR);

        return;
    }

    fwrite(text, 1, strlen(text), fp);

    fclose(fp);

    free(text);

    strncpy(currentFile, filename, MAX_PATH - 1);
    currentFile[MAX_PATH - 1] = '\0';

    updateStatus("File saved successfully");
}

/* OPEN FILE */

void openFile(void)
{
    OPENFILENAMEA ofn;

    char filename[MAX_PATH] = "";

    char *text;
    char *fixed;

    size_t bytesRead;
    size_t i;
    size_t j;

    FILE *fp;

    ZeroMemory(&ofn, sizeof(ofn));

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwndMain;
    ofn.lpstrFilter =
        "Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags =
        OFN_FILEMUSTEXIST |
        OFN_PATHMUSTEXIST |
        OFN_NOCHANGEDIR;

    if (!GetOpenFileNameA(&ofn))
        return;

    fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        MessageBoxA(
            hwndMain,
            "Unable to open the file.",
            "Open Error",
            MB_OK | MB_ICONERROR);

        return;
    }

    text = (char *)malloc(MAX_TEXT);

    if (text == NULL)
    {
        fclose(fp);
        return;
    }

    bytesRead = fread(text, 1, MAX_TEXT - 1, fp);

    text[bytesRead] = '\0';

    fclose(fp);

    /* convert lone \n to \r\n so the edit control shows lines correctly */
    fixed = (char *)malloc(MAX_TEXT * 2);

    if (fixed == NULL)
    {
        free(text);
        return;
    }

    j = 0;

    for (i = 0; i < bytesRead && j < (MAX_TEXT * 2) - 2; i++)
    {
        if (text[i] == '\n' && (i == 0 || text[i - 1] != '\r'))
            fixed[j++] = '\r';

        fixed[j++] = text[i];
    }

    fixed[j] = '\0';

    setNewDocument(fixed);

    strncpy(currentFile, filename, MAX_PATH - 1);
    currentFile[MAX_PATH - 1] = '\0';

    free(text);
    free(fixed);

    updateStatus("File opened successfully");
}

/* VIEW SAVED FILES */

void viewFiles(void)
{
    WIN32_FIND_DATAA findData;

    HANDLE searchHandle;

    char list[4000] = "SAVED FILES:\r\n\r\n";

    CreateDirectoryA("SavedFiles", NULL);

    searchHandle = FindFirstFileA(
        "SavedFiles\\*.txt",
        &findData);

    if (searchHandle == INVALID_HANDLE_VALUE)
    {
        MessageBoxA(
            hwndMain,
            "No saved files found.",
            "Saved Files",
            MB_OK | MB_ICONINFORMATION);

        return;
    }

    do
    {
        if (strlen(list) + strlen(findData.cFileName) + 3 < sizeof(list))
        {
            strcat(list, findData.cFileName);
            strcat(list, "\r\n");
        }

    } while (FindNextFileA(searchHandle, &findData));

    FindClose(searchHandle);

    MessageBoxA(
        hwndMain,
        list,
        "Saved Files",
        MB_OK | MB_ICONINFORMATION);
}

/* HANDLE TEXT CHANGE (records undo history) */

void handleTextChange(void)
{
    char *current;
    char *newLast;

    if (suppressChange)
        return;

    current = getText();

    if (current == NULL)
        return;

    if (lastText != NULL && strcmp(current, lastText) != 0)
    {
        newLast = duplicateText(current);

        if (newLast != NULL)
        {
            if (push(&undoStack, lastText))
            {
                clearStack(&redoStack);

                free(lastText);
                lastText = newLast;

                updateStatus("Text modified");
            }
            else
            {
                free(newLast);
            }
        }
    }

    free(current);
}

/* WINDOW PROCEDURE */

LRESULT CALLBACK WindowProcedure(
    HWND hwnd,
    UINT msg,
    WPARAM wp,
    LPARAM lp)
{
    switch (msg)
    {
    case WM_CREATE:
    {
        HMENU menu;
        HMENU fileMenu;
        HMENU editMenu;

        hwndMain = hwnd;

        menu = CreateMenu();
        fileMenu = CreatePopupMenu();
        editMenu = CreatePopupMenu();

        AppendMenuA(fileMenu, MF_STRING, ID_NEW, "New\tCtrl+N");
        AppendMenuA(fileMenu, MF_STRING, ID_OPEN, "Open\tCtrl+O");
        AppendMenuA(fileMenu, MF_STRING, ID_SAVE, "Save\tCtrl+S");
        AppendMenuA(fileMenu, MF_STRING, ID_VIEW, "View Saved Files");
        AppendMenuA(fileMenu, MF_SEPARATOR, 0, NULL);
        AppendMenuA(fileMenu, MF_STRING, ID_EXIT, "Exit");

        AppendMenuA(editMenu, MF_STRING, ID_UNDO, "Undo\tCtrl+Z");
        AppendMenuA(editMenu, MF_STRING, ID_REDO, "Redo\tCtrl+Y");

        AppendMenuA(menu, MF_POPUP, (UINT_PTR)fileMenu, "File");
        AppendMenuA(menu, MF_POPUP, (UINT_PTR)editMenu, "Edit");

        SetMenu(hwnd, menu);

        /* TEXT EDITING AREA */

        hwndEdit = CreateWindowExA(
            WS_EX_CLIENTEDGE,
            "EDIT",
            "",
            WS_CHILD |
                WS_VISIBLE |
                WS_VSCROLL |
                ES_MULTILINE |
                ES_AUTOVSCROLL |
                ES_WANTRETURN,
            10, 10, 760, 500,
            hwnd,
            (HMENU)ID_EDIT,
            GetModuleHandleA(NULL),
            NULL);

        if (hwndEdit == NULL)
            return -1;

        SendMessageA(hwndEdit, EM_SETLIMITTEXT, MAX_TEXT - 1, 0);

        /* STATUS BAR */

        hwndStatus = CreateWindowA(
            "STATIC",
            "Status: Ready | File: Untitled",
            WS_CHILD | WS_VISIBLE,
            10, 520, 760, 25,
            hwnd,
            (HMENU)ID_STATUS,
            GetModuleHandleA(NULL),
            NULL);

        if (hwndStatus == NULL)
            return -1;

        lastText = duplicateText("");

        if (lastText == NULL)
            return -1;

        CreateDirectoryA("SavedFiles", NULL);

        return 0;
    }

    case WM_SETFOCUS:
    {
        if (hwndEdit != NULL)
            SetFocus(hwndEdit);

        return 0;
    }

    case WM_SIZE:
    {
        int width;
        int height;

        if (hwndEdit == NULL || hwndStatus == NULL)
            return 0;

        width = LOWORD(lp);
        height = HIWORD(lp);

        MoveWindow(hwndEdit, 10, 10, width - 20, height - 65, TRUE);
        MoveWindow(hwndStatus, 10, height - 45, width - 20, 25, TRUE);

        return 0;
    }

    case WM_COMMAND:
    {
        if ((HWND)lp == hwndEdit && HIWORD(wp) == EN_CHANGE)
        {
            handleTextChange();
            return 0;
        }

        switch (LOWORD(wp))
        {
        case ID_NEW:
            newFile();
            break;

        case ID_OPEN:
            openFile();
            break;

        case ID_SAVE:
            saveFile();
            break;

        case ID_VIEW:
            viewFiles();
            break;

        case ID_UNDO:
            undo();
            break;

        case ID_REDO:
            redo();
            break;

        case ID_EXIT:
            DestroyWindow(hwnd);
            break;
        }

        return 0;
    }

    case WM_DESTROY:
    {
        clearStack(&undoStack);
        clearStack(&redoStack);

        free(lastText);
        lastText = NULL;

        PostQuitMessage(0);

        return 0;
    }
    }

    return DefWindowProcA(hwnd, msg, wp, lp);
}

/* MAIN FUNCTION */

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow)
{
    WNDCLASSA wc;
    HWND hwnd;
    MSG msg;
    HACCEL hAccel;

    ACCEL accels[5];

    (void)hPrevInstance;
    (void)lpCmdLine;

    ZeroMemory(&wc, sizeof(wc));

    wc.lpfnWndProc = WindowProcedure;
    wc.hInstance = hInstance;
    wc.lpszClassName = "UndoRedoEditorWindow";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    if (!RegisterClassA(&wc))
    {
        MessageBoxA(NULL, "Window registration failed.", "Error",
                    MB_OK | MB_ICONERROR);
        return 1;
    }

    hwnd = CreateWindowA(
        "UndoRedoEditorWindow",
        "Undo-Redo Text Editor",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        900,
        650,
        NULL,
        NULL,
        hInstance,
        NULL);

    if (hwnd == NULL)
    {
        MessageBoxA(NULL, "Unable to create window.", "Error",
                    MB_OK | MB_ICONERROR);
        return 1;
    }

    /* KEYBOARD SHORTCUTS */

    accels[0].fVirt = FCONTROL | FVIRTKEY;
    accels[0].key = 'Z';
    accels[0].cmd = ID_UNDO;

    accels[1].fVirt = FCONTROL | FVIRTKEY;
    accels[1].key = 'Y';
    accels[1].cmd = ID_REDO;

    accels[2].fVirt = FCONTROL | FVIRTKEY;
    accels[2].key = 'S';
    accels[2].cmd = ID_SAVE;

    accels[3].fVirt = FCONTROL | FVIRTKEY;
    accels[3].key = 'O';
    accels[3].cmd = ID_OPEN;

    accels[4].fVirt = FCONTROL | FVIRTKEY;
    accels[4].key = 'N';
    accels[4].cmd = ID_NEW;

    hAccel = CreateAcceleratorTableA(accels, 5);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    while (GetMessageA(&msg, NULL, 0, 0) > 0)
    {
        if (hAccel == NULL || !TranslateAcceleratorA(hwnd, hAccel, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }

    if (hAccel != NULL)
        DestroyAcceleratorTable(hAccel);

    return (int)msg.wParam;
}