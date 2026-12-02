#include <stdio.h>
#include <windows.h>

#define MAX_BUF 1024

int main() {
    HANDLE hPipe;
    const char *pipeName = "\\\\.\\pipe\\myfifo";
    char buf[MAX_BUF];
    DWORD bytesRead;

    /* Open the existing named pipe */
    hPipe = CreateFileA(
        pipeName,
        GENERIC_READ,
        0,
        NULL,
        OPEN_EXISTING,
        0,
        NULL
    );

    if (hPipe == INVALID_HANDLE_VALUE) {
        printf("Failed to open pipe. Error: %lu\n", GetLastError());
        return 1;
    }

    /* Read message from the pipe and display it */
    if (ReadFile(hPipe, buf, MAX_BUF - 1, &bytesRead, NULL) && bytesRead > 0) {
        buf[bytesRead] = '\0';
        printf("Writer: %s\n", buf);
    }

    CloseHandle(hPipe);
    return 0;
}