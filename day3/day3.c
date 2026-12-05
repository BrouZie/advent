#ifdef _WIN32
#include "../src/platform/win.h"
#else
#include "../src/platform/linux.h"
#endif

#include "../src/lib/StringView.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    size_t row;
    size_t col;
} Pos;

typedef struct
{
    const char* data;
    size_t rows;
    size_t cols;
} GridMap;

typedef enum
{
    DOT,
    HASH,
    UNKNOWN
} PieceType;

GridMap gmap_create(const char* data, size_t rows, size_t cols);
PieceType piece_type_at(const GridMap* map, size_t row, size_t col);
const char* piece_to_str(PieceType type);

int is_square(GridMap* map, Pos p1, Pos p2, Pos p3, Pos p4);
int squares_in_gmap(GridMap* map);

static char Input[1024 * 1024];

int main(void)
{
    char* buf_tmp = (char*)malloc(1024*1024);
    StringView lines = read_advent_input("input.txt", buf_tmp, 1024*1024);

    // cols and rows are the same length
    StringView tmp_sv = lines;
    size_t cols = sv_split_by_delim(&tmp_sv, '\n').len;
#ifdef _WIN32
    --cols; // Windows has '\r'
            // TODO: Add something broader/more comprehensive then current sv funcs
            // - so that we don't have to to this shit.
#endif
    size_t rows = cols;

    char* p_tmp = Input;
    while (lines.len > 0)
    {
        StringView tmp = sv_split_by_delim(&lines, '\n');
        StringView line = sv_split_by_delim(&tmp, '\r');

        memcpy(p_tmp, line.data, line.len);
        p_tmp += line.len;
    }
    free(buf_tmp);

    GridMap map = gmap_create(Input, rows, cols);
    int squares = squares_in_gmap(&map);
    printf("Squares in the input: %d\n", squares);

    return 0;
}

GridMap gmap_create(const char* data, size_t rows, size_t cols)
{
    return (GridMap) { .data = data, .cols = cols, .rows = rows };
}

const char* piece_to_str(PieceType type)
{
    switch (type)
    {
        case DOT:  return "'.'";
        case HASH: return "'#'";
        default:   return "'Unknown type'";
    }
}

PieceType piece_type_at(const GridMap* map, size_t row, size_t col)
{
    if ((row >= map->rows) || ((size_t)col >= map->cols))
    {
        return UNKNOWN;
    }
    char c = map->data[row * map->cols + col];
    switch (c)
    {
        case '.': return DOT;
        case '#': return HASH;
        default:  return UNKNOWN;
    }
}

int is_square(GridMap* map, Pos p1, Pos p2, Pos p3, Pos p4)
{
    return piece_type_at(map, p1.row, p1.col) == HASH && piece_type_at(map, p2.row, p2.col) == HASH &&
           piece_type_at(map, p3.row, p3.col) == HASH && piece_type_at(map, p4.row, p4.col) == HASH;
}

int squares_in_gmap(GridMap* map)
{
    int squares = 0;
    for (size_t row = 0; row < map->rows; ++row)
    {
        for (size_t col = 0; col < map->cols; ++col)
        {
            if (piece_type_at(map, row, col) == HASH)
            {
                for (size_t row_shift = 0; row_shift < map->rows - row; ++row_shift)
                {
                    for (size_t col_shift = 1; col_shift < map->cols - col; ++col_shift)
                    {
                        if (piece_type_at(map, row + row_shift, col + col_shift) != HASH)
                        {
                            continue;
                        }
                        Pos p1 = { row, col }; // base position
                        Pos p2 = { row + row_shift, col + col_shift };
                        Pos p3 = { p1.row + col_shift, p1.col - row_shift };
                        Pos p4 = { p2.row + col_shift, p2.col - row_shift };

                        if (!(p3.row < map->rows && p3.col < map->cols && p4.row < map->rows && p4.col < map->cols))
                        {
                            continue;
                        }

                        if (is_square(map, p1, p2, p3, p4))
                        {
                            ++squares;
                        }
                    }
                }
            }
        }
    }
    return squares;
}
