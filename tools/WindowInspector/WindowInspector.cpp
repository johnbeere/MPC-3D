#include <windows.h>
#include <psapi.h>
#include <stdio.h>
#include <string>

#pragma comment(lib, "psapi.lib")

// Global file pointer for output
FILE* g_outputFile = nullptr;

struct WindowInfo {
    HWND hwnd;
    char title[512];
    char className[256];
    DWORD styles;
    DWORD exStyles;
    char processName[MAX_PATH];
    DWORD processId;
};

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    if (!IsWindowVisible(hwnd)) {
        return TRUE;
    }

    WindowInfo info = {0};
    info.hwnd = hwnd;

    // Get window title
    GetWindowTextA(hwnd, info.title, sizeof(info.title));

    // Skip windows without titles (unless they're fullscreen)
    RECT rect;
    GetWindowRect(hwnd, &rect);
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    bool isFullscreen = (width >= 1920 && height >= 1080); // Likely fullscreen

    if (strlen(info.title) == 0 && !isFullscreen) {
        return TRUE;
    }

    // Get window class
    GetClassNameA(hwnd, info.className, sizeof(info.className));

    // Get styles
    info.styles = GetWindowLong(hwnd, GWL_STYLE);
    info.exStyles = GetWindowLong(hwnd, GWL_EXSTYLE);

    // Get process name
    GetWindowThreadProcessId(hwnd, &info.processId);
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, info.processId);
    if (hProcess) {
        GetModuleBaseNameA(hProcess, NULL, info.processName, sizeof(info.processName));
        CloseHandle(hProcess);
    }

    // Print info
    FILE* out = g_outputFile ? g_outputFile : stdout;
    fprintf(out, "\n========================================\n");
    fprintf(out, "Window Title: %s\n", strlen(info.title) ? info.title : "(no title)");
    fprintf(out, "Process: %s (PID: %u)\n", info.processName, info.processId);
    fprintf(out, "Window Class: %s\n", info.className);
    fprintf(out, "Size: %dx%d at (%d,%d)\n", width, height, rect.left, rect.top);
    fprintf(out, "HWND: 0x%p\n", info.hwnd);

    fprintf(out, "\nWindow Styles (0x%08X):\n", info.styles);
    if (info.styles & WS_POPUP) fprintf(out, "  WS_POPUP\n");
    if (info.styles & WS_CHILD) fprintf(out, "  WS_CHILD\n");
    if (info.styles & WS_VISIBLE) fprintf(out, "  WS_VISIBLE\n");
    if (info.styles & WS_DISABLED) fprintf(out, "  WS_DISABLED\n");
    if (info.styles & WS_CLIPCHILDREN) fprintf(out, "  WS_CLIPCHILDREN\n");
    if (info.styles & WS_CLIPSIBLINGS) fprintf(out, "  WS_CLIPSIBLINGS\n");
    if (info.styles & WS_BORDER) fprintf(out, "  WS_BORDER\n");
    if (info.styles & WS_CAPTION) fprintf(out, "  WS_CAPTION\n");
    if (info.styles & WS_SYSMENU) fprintf(out, "  WS_SYSMENU\n");
    if (info.styles & WS_THICKFRAME) fprintf(out, "  WS_THICKFRAME\n");
    if (info.styles & WS_MINIMIZEBOX) fprintf(out, "  WS_MINIMIZEBOX\n");
    if (info.styles & WS_MAXIMIZEBOX) fprintf(out, "  WS_MAXIMIZEBOX\n");

    fprintf(out, "\nExtended Styles (0x%08X):\n", info.exStyles);
    if (info.exStyles & WS_EX_TOPMOST) fprintf(out, "  WS_EX_TOPMOST\n");
    if (info.exStyles & WS_EX_TOOLWINDOW) fprintf(out, "  WS_EX_TOOLWINDOW\n");
    if (info.exStyles & WS_EX_NOACTIVATE) fprintf(out, "  WS_EX_NOACTIVATE\n");
    if (info.exStyles & WS_EX_LAYERED) fprintf(out, "  WS_EX_LAYERED\n");
    if (info.exStyles & WS_EX_TRANSPARENT) fprintf(out, "  WS_EX_TRANSPARENT\n");
    if (info.exStyles & WS_EX_APPWINDOW) fprintf(out, "  WS_EX_APPWINDOW\n");
    if (info.exStyles & WS_EX_WINDOWEDGE) fprintf(out, "  WS_EX_WINDOWEDGE\n");
    if (info.exStyles & WS_EX_CLIENTEDGE) fprintf(out, "  WS_EX_CLIENTEDGE\n");
    if (info.exStyles & WS_EX_CONTEXTHELP) fprintf(out, "  WS_EX_CONTEXTHELP\n");
    if (info.exStyles & WS_EX_ACCEPTFILES) fprintf(out, "  WS_EX_ACCEPTFILES\n");

    // Check if it's the foreground window
    if (GetForegroundWindow() == hwnd) {
        fprintf(out, "\n*** THIS IS THE FOREGROUND WINDOW ***\n");
    }

    return TRUE;
}

int main(int argc, char* argv[]) {
    printf("Window Inspector Utility\n");
    printf("========================\n");

    // Get output filename from command line, or use default
    const char* outputFile = (argc > 1) ? argv[1] : "window_output.txt";

    printf("\nWaiting 10 seconds before scanning...\n");
    printf("Switch to your fullscreen 3D application now!\n");
    printf("Output will be saved to: %s\n\n", outputFile);

    for (int i = 10; i > 0; i--) {
        printf("\r%d seconds remaining... ", i);
        fflush(stdout);
        Sleep(1000);
    }

    printf("\r\nScanning windows now...\n\n");

    // Open output file
    g_outputFile = fopen(outputFile, "w");
    if (!g_outputFile) {
        printf("Error: Could not create output file!\n");
        return 1;
    }

    // Write header to file
    fprintf(g_outputFile, "Window Inspector Utility\n");
    fprintf(g_outputFile, "========================\n");
    fprintf(g_outputFile, "\nEnumerating all visible windows...\n");
    fprintf(g_outputFile, "(Focus is on fullscreen windows and windows with titles)\n");

    EnumWindows(EnumWindowsProc, 0);

    fprintf(g_outputFile, "\n\n========================================\n");
    fprintf(g_outputFile, "Enumeration complete.\n");

    fclose(g_outputFile);
    g_outputFile = nullptr;

    printf("Done! Output saved to: %s\n", outputFile);
    printf("Exiting...\n");

    return 0;
}
