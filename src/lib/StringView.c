#include "StringView.h"
#include <stdlib.h>

StringView sv_create(const char* cstr)
{
    return (StringView) {
        .data = cstr,
        .len  = strlen(cstr),
    };
}

StringView sv_split_by_delim(StringView* sv, char delim)
{
    size_t i = 0;
    while (i < sv->len && sv->data[i] != delim)
    {
        ++i;
    }

    if (i < sv->len)
    {
        StringView out = {
            .data = sv->data,
            .len  = i
        };
        sv->data += i + 1; // skip delim
        sv->len  -= i + 1;
        return out;
    }

    // sv->len = 0 //
    StringView out = {
        .data = sv->data,
        .len  = sv->len
    };
    sv->data += i;
    sv->len  += i;

    return out;
}

void sv_chop_left(StringView* sv, size_t n)
{
    if (sv->len < n)
    {
        n = sv->len;
    }
    sv->len -= n;
}

void sv_chop_right(StringView* sv, size_t n)
{
    if (sv->len < n)
    {
        n = sv->len;
    }
    sv->data += n;
    sv->len  -= n;
}

void sv_chop(StringView* sv, size_t n)
{
    sv_chop_left(sv, n);
    sv_chop_right(sv, n);
}

void sv_strip_left(StringView* sv, char delim)
{
    size_t i = 0;
    while (i < sv->len && sv->data[i] == delim)
    {
        ++sv->data;
        --sv->len;
    }
}

void sv_strip_right(StringView* sv, char delim)
{
    size_t i = 0;
    while (i < sv->len && sv->data[i] == delim)
    {
        --sv->len;
    }
}

void sv_strip(StringView* sv, char delim)
{
    sv_strip_left(sv, delim);
    sv_strip_right(sv, delim);
}

char* sv_to_cstr(StringView sv)
{
    char* cstr = (char*)malloc(sv.len + 1);
    if (!cstr) return NULL;

    memcpy(cstr, sv.data, sv.len);
    cstr[sv.len] = '\0';
    return cstr;
}
