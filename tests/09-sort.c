#include <assert.h>

static void check_sorts(const int keys[], int length)
{
    const int gaps[] = {5, 3, 1};
    void (*const sorts[])(Record *, int) = {insertion_sort, bubble_sort, quick_sort, selection_sort,
                                            heap_sort};
    bool nonnegative = true;
    for (int i = 0; i < length; ++i)
        if (keys[i] < 0)
            nonnegative = false;
    for (int method = 0; method < (nonnegative ? 8 : 7); ++method)
    {
        Record data[16];
        Record scratch[16];
        Record *records = length == 0 ? NULL : data;
        Record *buffer = length < 2 ? NULL : scratch;
        for (int i = 0; i < length; ++i) records[i] = (Record){keys[i], i};
        if (method < 5)
            sorts[method](records, length);
        else if (method == 5)
            shell_sort(records, length, gaps, 3);
        else if (method == 6)
            merge_sort(records, length, buffer);
        else
            radix_sort(records, length, buffer);
        bool seen[16] = {false};
        for (int i = 0; i < length; ++i)
        {
            int id = records[i].id;
            assert(id >= 0 && id < length && !seen[id]);
            seen[id] = true;
            assert(records[i].key == keys[id]);
            if (i > 0)
            {
                assert(records[i - 1].key <= records[i].key);
                if ((method < 2 || method >= 6) && records[i - 1].key == records[i].key)
                    assert(records[i - 1].id < id);
            }
        }
    }
}

int main(void)
{
    int keys[7];
    int combinations = 1;
    for (int length = 0; length <= 7; ++length)
    {
        for (int code = 0; code < combinations; ++code)
        {
            int value = code;
            for (int i = 0; i < length; ++i)
            {
                keys[i] = value % 3;
                value /= 3;
            }
            check_sorts(keys, length);
        }
        combinations *= 3;
    }
    check_sorts((int[]){INT_MAX, 100, 10, 9, 0, INT_MAX, 1, 99, 999}, 9);
    check_sorts((int[]){INT_MIN, 0, -1, INT_MAX, INT_MIN}, 5);
    check_sorts((int[]){16, 25, 12, 30, 47, 11, 23, 36, 9, 18, 31}, 11);
    check_sorts((int[]){52, 49, 80, 36, 14, 58, 61, 97, 23, 75}, 10);
    check_sorts((int[]){47, 33, 61, 82, 72, 11, 25, 47}, 8);
    check_sorts((int[]){25, 49, 21, 25, 37, 8, 16}, 7);
    return 0;
}
