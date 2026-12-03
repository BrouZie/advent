#include "win.h"

#include <stdio.h>
#include <windows.h>

size_t read_input_str(const char* path, char* str, size_t size)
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
        return -1;
    }

    DWORD bytes_read = {};
    if (!ReadFile(hFile, str, size, &bytes_read, NULL))
    {
        printf("ReadFile failed with error %ld\n", GetLastError());
        return -1;
    };

    size_t str_len = bytes_read - 1;
    while (str[str_len] == '\r' || str[str_len] == '\n')
    {
        --str_len;
    }

    str[str_len + 1] = '\0';

    CloseHandle(hFile);

    return bytes_read;
}
