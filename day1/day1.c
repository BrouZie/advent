#ifdef _WIN32
#include "../src/platform/win.h"
#else
#include "../platform/linux.h"
#endif

#include "../src/lib/StringView.h"

#include <stdlib.h>
#include <stdlib.h>
#include <stdio.h>

static int Input[4096];

int test_input[] = { 1, 5, 3, 7, 4, 2, 5, 6, 7, 7 };

typedef struct
{
    int*   arr; // Free this one
    int*   counts;
    size_t len;
} Arr_Unique;

int argmax(int* data, size_t len);
int argmin(int* data, size_t len);
Arr_Unique make_unique(int* arr, size_t len);

int main(int argc, char** argv)
{
    // NOT SURE WHY, BUT THIS IS INCORRECT - BUUUUUU!
    // I GET DIFFERENT LISTS RANDOMLY IT SEEMS
    if (argc < 2)
    {
        fprintf(stderr, "usage: %s <input.txt>\n", argv[0]);
        return 1;
    }

    char* buf_tmp = (char*)malloc(1024*1024);

    StringView sv = read_advent_input(argv[1], buf_tmp, 1024*1024);

    int i = 0;
    while (sv.len > 0)
    {
        StringView tmp = sv_split_by_delim(&sv, '\n');
        StringView line = sv_split_by_delim(&tmp, '\r');

        char* cstr = sv_to_cstr(line);
        int sample = atoi(cstr);
        free(cstr);

        Input[i++] = sample;
    }

    free(buf_tmp);

    Arr_Unique unique = make_unique(Input, i);

    printf("\nValues:\n");
    for (size_t i = 0; i < unique.len; ++i)
    {
        printf(" %d ", unique.arr[i]);
    }
    printf("\n\n");

    printf("Counts:\n");
    for (size_t i = 0; i < unique.len; ++i)
    {
        printf(" %d ", unique.counts[i]);
    }
    printf("\n\n");
    printf("Length of both lists = %zu\n\n", unique.len);

    // Part 1 //
    int high_idx_first  = argmax(unique.counts, unique.len);
    unique.counts[high_idx_first] = 0;

    int high_idx_second = argmax(unique.counts, unique.len);
    unique.counts[high_idx_second] = 0;
    int high_idx_third  = argmax(unique.counts, unique.len);
    unique.counts[high_idx_third] = 0;

    unique.counts[high_idx_first]  = 7;
    unique.counts[high_idx_second] = 6;
    unique.counts[high_idx_third]  = 5;

    printf("Highest: %d\n", unique.arr[high_idx_first]);
    printf("2nd:     %d\n", unique.arr[high_idx_second]);
    printf("3rd:     %d\n", unique.arr[high_idx_third]);

    printf("\nMultiplied gives us: %d\n", unique.arr[high_idx_first] * unique.arr[high_idx_second] * unique.arr[high_idx_third]);
    printf("\n");

    // Part 2 //
    int low_idx_first  = argmin(unique.counts, unique.len);
    unique.counts[low_idx_first] = 5;

    int low_idx_second = argmin(unique.counts, unique.len);
    unique.counts[low_idx_second] = 5;
    int low_idx_third  = argmin(unique.counts, unique.len);
    unique.counts[low_idx_third] = 5;

    printf("Lowest:  %d\n", unique.arr[low_idx_first]);
    printf("2nd:     %d\n", unique.arr[low_idx_second]);
    printf("3rd:     %d\n", unique.arr[low_idx_third]);

    printf("\nMultiplied gives us: %d\n", unique.arr[low_idx_first] * unique.arr[low_idx_second] * unique.arr[low_idx_third]);

    free(unique.arr);

    return 0;
}

int argmax(int* data, size_t len)
{
    size_t highest_so_far = data[0];
    for (size_t i = 0; i < len; ++i)
    {
        if (data[i] > data[highest_so_far])
        {
            highest_so_far = i;
        }
    }
    return highest_so_far;
}

int argmin(int* data, size_t len)
{
    size_t lowest_so_far = data[0];
    for (size_t i = 0; i < len; ++i)
    {
        if (data[i] < data[lowest_so_far])
        {
            lowest_so_far = i;
        }
    }
    return lowest_so_far;
}

int is_inside(int num, int* arr, size_t len)
{
    int is_inside = 0;
    for (size_t i = 0; i < len; ++i)
    {
        if (num == arr[i]) is_inside = 1;
    }
    return is_inside;
}

// return -1 of not found
int index_in_arr(int num, int* arr, size_t len)
{
    for (size_t i = 0; i < len; ++i)
    {
        if (num == arr[i]) return i;
    }
    return -1;
}

Arr_Unique make_unique(int* arr, size_t len)
{
    int* arr_mem    = malloc(2 * len * sizeof(*arr));
    int* unique_arr = arr_mem;
    int* count_arr  = unique_arr + len;

    if (!unique_arr) return (Arr_Unique){};

    int idx = 0;
    for (size_t i = 0; i < len; ++i)
    {
        if (is_inside(arr[i], unique_arr, len))
        {
            // already exists
            int count_idx = index_in_arr(arr[i], unique_arr, idx);
            ++count_arr[count_idx];
        }
        else
        {
            unique_arr[idx]  = arr[i];
            count_arr[idx++] = 1;
        }
    }

    return (Arr_Unique) {
        .arr    = unique_arr,
        .counts = count_arr,
        .len    = idx
    };
}
