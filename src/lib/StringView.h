#ifndef STRINGV_H
#define STRINGV_H

#include <string.h>

typedef struct
{
    const char* data;
    size_t len;
} StringView;

StringView sv_create(const char* cstr);
StringView sv_split_by_delim(StringView* sv, char delim);

void sv_chop(StringView* sv, size_t n);
void sv_chop_left(StringView* sv, size_t n);
void sv_chop_right(StringView* sv, size_t n);

void sv_strip(StringView* sv, char delim);
void sv_strip_left(StringView* sv, char delim);
void sv_strip_right(StringView* sv, char delim);

char* sv_to_cstr(StringView sv);

#endif // STRINGV_H
