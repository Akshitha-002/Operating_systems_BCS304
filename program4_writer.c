#include <stdio.h>
#include <windows.h>

#define MAX_BUF 1024

int main() {
    HANDLE hPipe;
    const char *pipeName = "\\\\.\\pipe\\myfifo";
    const char *msg = "Hi";
    DWORD bytesWritten;

    /* Create the named pipe (FIFO equivalent on Windows) */
    hPipe = CreateNamedPipeA(
        pipeName,
        PIPE_ACCESS_OUTBOUND,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT,
        1,
        MAX_BUF,
        MAX_BUF,
        0,
        NULL
    );

    if (hPipe == INVALID_HANDLE_VALUE) {
        printf("Failed to create named pipe. Error: %lu\n", GetLastError());
        return 1;
    }

    printf("Run Reader process to read the FIFO File\n");

    /* Wait for the reader process to connect */
    if (!ConnectNamedPipe(hPipe, NULL)) {
        if (GetLastError() != ERROR_PIPE_CONNECTED) {
            printf("Failed to connect reader. Error: %lu\n", GetLastError());
            CloseHandle(hPipe);
            return 1;
        }
    }

    /* Write "Hi" (including null terminator) to the pipe */
    WriteFile(hPipe, msg, (DWORD)(strlen(msg) + 1), &bytesWritten, NULL);

    DisconnectNamedPipe(hPipe);
    CloseHandle(hPipe);
    return 0;
}