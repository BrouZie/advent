#include "linux.h"

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

StringView read_advent_input(const char* path, char* buf, size_t size)
{
    int fd = open(path, O_RDONLY);
    if (fd == -1)
    {
        perror("open");
        return (StringView){};
    }

    size_t bytes_read = read(fd, buf, size);
    if (bytes_read == -1)
    {
        perror("read");
        return (StringView){};
    }
    close(fd);

    return (StringView) {
        .data = buf,
        .len  = bytes_read
    };
}
