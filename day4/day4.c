#ifdef _WIN32
#include "../src/platform/win.h"
#else
#include "../src/platform/linux.h"
#endif

#include "../src/lib/StringView.h"
#include <stdio.h>

char Buf[4096*1024];

char Input[] = "rgbrgbrgbr\n"
               "?rv\n"
               "o??v???y\n"
               "??bg?v??\n"
               "??b?????\n"
               "???\n";

typedef struct
{
    StringView items[4096];
    size_t count;
} ArrSv;

const char* get_barcode_instruction(StringView sv);

int main(void)
{
    StringView sv = read_advent_input("input.txt", Buf, sizeof(Buf));

    // StringView sv = sv_create(Input);
    ArrSv lines;

    size_t i = 0;
    while (sv.len > 0)
    {
        StringView line = sv_split_by_delim(&sv, '\n');

        lines.items[i++] = line;
        ++lines.count;
    }

    const char* instr = get_barcode_instruction(lines.items[0]);
    printf("barcode: %.*s -> \tinstruction: %s\n", lines.items[0].len, lines.items[0].data, instr);

    return 0;
}

const char* get_barcode_instruction(StringView sv)
{
    char buf[256];

    for (size_t i = 0; i < sv.len; ++i)
    {
        buf[i] = sv.data[i];
    }

    return buf;
}
