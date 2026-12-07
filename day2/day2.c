#ifdef _WIN32
#include "../src/platform/win.h"
#else
#include "../src/platform/linux.h"
#endif
#include <stdio.h>
#include <string.h>

// Input buffer
char InstrSet[4096];

int  get_distance(char from, char to);
int  execute_robo_instuctions(const char* instr_set, char start_pos);
void optimize_instr_set(char* instr_set);

void test_robo_execution(void);

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        fprintf(stderr, "usage: %s <input.txt>\n", argv[0]);
        return 1;
    }

    StringView sv = read_advent_input(argv[1], InstrSet, sizeof(InstrSet));

    int chop_len = 1;
#ifdef _WIN32
    chop_len = 2; // yuck '\r'
#endif
    sv_chop_right(&sv, chop_len);

    printf("Part 1:\n");
    printf("Distance = %d\n", execute_robo_instuctions(sv.data, 'r'));

    printf("\nPart 2:\n");
    optimize_instr_set(InstrSet);
    printf("Distance = %d\n", execute_robo_instuctions(sv.data, 'r'));

    return 0;
}

void optimize_instr_set(char* instr_set)
{
    char start_instr = 'r';
    char prev_instr  = start_instr;

    size_t n = strlen(instr_set);
    for (size_t i = 0; i < n; ++i)
    {
        size_t highest_dist = 0;
        size_t next_char_idx = i;
        for (size_t j = i; j < n; ++j)
        {
            size_t dist = get_distance(prev_instr, instr_set[j]);
            if (dist > highest_dist)
            {
                highest_dist  = dist;
                next_char_idx = j;
            }
        }
        char tmp                 = instr_set[i];
        instr_set[i]             = instr_set[next_char_idx];
        instr_set[next_char_idx] = tmp;
        prev_instr               = instr_set[i];
    }
}

int execute_robo_instuctions(const char* instr_set, char start_pos)
{
    char current_from = start_pos;
    int tot_distance  = 0;

    for (size_t i = 0; i < strlen(instr_set); ++i)
    {
        int dist = get_distance(current_from, instr_set[i]);
        tot_distance += dist;

        current_from = instr_set[i];
    }
    return tot_distance;
}

int get_distance(char from, char to)
{
    if (from == to)
    {
        return 6;
    }

    const char* road = "roygbvroygbv";
    size_t start_pos = 0;
    for (; start_pos < strlen(road); ++start_pos)
    {
        if (road[start_pos] == from)
        {
            break;
        }
    }

    size_t end_pos = start_pos;
    for (; end_pos < strlen(road); ++end_pos)
    {
        if (road[end_pos] == to)
        {
            break;
        }
    }

    return end_pos - start_pos;
}

void test_robo_execution(void)
{
    const char* instr_set_arr[] = { "roygbv", "vbgyor", "vvvvvv" };

    int tot_distance1 = execute_robo_instuctions(instr_set_arr[0], 'r');
    printf("Total distance is %d\n", tot_distance1);

    int tot_distance2 = execute_robo_instuctions(instr_set_arr[1], 'r');
    printf("Total distance is %d\n", tot_distance2);

    int tot_distance3 = execute_robo_instuctions(instr_set_arr[2], 'r');
    printf("Total distance is %d\n", tot_distance3);
}
