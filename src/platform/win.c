#include "win.h"

#include <stdio.h>
#include <windows.h>

StringView read_advent_input(const char* path, char* buf, size_t size)
{
    HANDLE hFile = CreateFileA(
        path,
        GENERIC_READ,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (hFile == INVALID_HANDLE_VALUE)
    {
        printf("CreateFileA failed with error %ld\n", GetLastError());
        return (StringView) {};
    }

    DWORD bytes_read = {};
    if (!ReadFile(hFile, buf, size, &bytes_read, NULL))
    {
        printf("ReadFile failed with error %ld\n", GetLastError());
        return (StringView) {};
    };

    CloseHandle(hFile);

    return (StringView) {
        .data = buf,
        .len  = bytes_read,
    };
}
