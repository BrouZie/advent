#include <stdio.h>
#include <stdlib.h>

static char* Input1 = "#...#"
                      "....."
                      "....."
                      "....."
                      "#...#";

static char* Input2 = ".#..."
                      "....#"
                      "....."
                      "#...."
                      "...#.";

static char* Input3 = "..#.."
                      "....."
                      "#...#"
                      "....."
                      "..#..";

static char* Input4 = "....#.."
                      "......."
                      "#......"
                      "......."
                      "......#"
                      "......."
                      "..#....";

// contains 6
static char* Input5 = "#..#..#"
                      "......."
                      "......."
                      "#..#..#"
                      "......."
                      "......."
                      "#..#..#";

// contains 6
static char* Input6 = "..#...."
                      "....#.."
                      ".#....#"
                      "...#..."
                      "#....#."
                      "..#...."
                      "....#..";

// contains 5
static char* Input7 = "#.###"
                      ".##.#"
                      "##.##"
                      ".#.#."
                      ".##.#";

// contains 196
static char* Input8 = "#######"
                      "#######"
                      "#######"
                      "#######"
                      "#######"
                      "#######"
                      "#######";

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
PieceType piece_type_at(const GridMap* map, int row, int col);
const char* piece_to_str(PieceType type);

int is_square(GridMap* map, Pos top_l, Pos top_r, Pos bot_l, Pos bot_r);
int squares_in_gmap_naive(GridMap* map);
int squares_in_gmap(GridMap* map);

int main(void)
{
    // size_t rows = 141;
    // size_t cols = 141;
    GridMap map = gmap_create(Input5, 7, 7);

    int squares = squares_in_gmap(&map);
    printf("Amount of squares: %d\n", squares);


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

PieceType piece_type_at(const GridMap* map, int row, int col)
{
    if ((row < 0 || (size_t)row > map->rows) || (col < 0 || (size_t)col > map->cols))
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

// Should be 6
// #..#..#
// .......
// .......
// #..#..#
// .......
// .......
// #..#..#

// Should be 1
// ..#..
// .....
// #...#
// .....
// ..#..

// Should be 1
// ....#..                  width, height = 7
// .......                  width + height = 14
// #......
// .......
// ......#
// .......
// ..#....

// Should be 1?
// ....#..
// .......
// #......
// .......
// ......#
// .......
// ..#....

// 0     1     2     3     4
// ..#.. ..... #...# ..... ..#..

// top_l = (0, 2)
// top_r = (2, 0)
// bot_l = (2, 4)
// bot_r = (4, 2)

// 0       1       2       3       4       5       6
// ....#.. ....... #...... ....... ......# ....... ..#....

// top_l = (0, 4)
// top_r = (2, 0)
// bot_l = (4, 6)
// bot_r = (6, 2)

int squares_in_gmap(GridMap* map)
{
    int squares = 0;
    for (size_t row = 0; row < map->rows; ++row)
    {
        for (size_t col = 0; col < map->cols; ++col)
        {
            if (piece_type_at(map, row, col) == HASH)
            {
                int pos_shifter = 1;
                while ((col + pos_shifter) < map->cols)
                {
                    // candidate_positions() ->
                    Pos top_l = { row, col };
                    Pos top_r = { row, col + pos_shifter };
                    Pos bot_l = { row + pos_shifter, col };
                    Pos bot_r = { row + pos_shifter, col + pos_shifter };
                    if (is_square(map, top_l, top_r, bot_l, bot_r))
                    {
                        printf("Square at Pos: (%zu, %zu)\n", top_l.row, top_l.col);
                        ++squares;
                    }
                    ++pos_shifter;
                }
            }
        }
    }
    return squares;
}

int squares_in_gmap_naive(GridMap* map)
{
    int squares = 0;
    for (size_t row = 0; row < map->rows; ++row)
    {
        for (size_t col = 0; col < map->cols; ++col)
        {
            if (piece_type_at(map, row, col) == HASH)
            {
                int pos_shifter = 1;
                while ((col + pos_shifter) < map->cols)
                {
                    Pos top_l = { row, col };
                    Pos top_r = { row, col + pos_shifter };
                    Pos bot_l = { row + pos_shifter, col };
                    Pos bot_r = { row + pos_shifter, col + pos_shifter };
                    if (is_square(map, top_l, top_r, bot_l, bot_r))
                    {
                        printf("Square at Pos: (%zu, %zu)\n", top_l.row, top_l.col);
                        ++squares;
                    }
                    ++pos_shifter;
                }
            }
        }
    }
    return squares;
}
