#include <assert.h>
#include <limits.h>

static void test_unsorted_search(void)
{
    const int values[] = {4, -3, 4, 0};
    ListNode fourth = {0, NULL};
    ListNode third = {4, &fourth};
    ListNode second = {-3, &third};
    ListNode first = {4, &second};

    assert(array_find_first(values, 4, 4) == 0);
    assert(array_find_first(values, 4, -3) == 1);
    assert(array_find_first(values, 4, 0) == 3);
    assert(array_find_first(values, 4, 9) == -1);
    assert(list_find_first(&first, 4) == 0);
    assert(list_find_first(&first, -3) == 1);
    assert(list_find_first(&first, 0) == 3);
    assert(list_find_first(&first, 9) == -1);
}

static void test_empty_and_singleton_search(void)
{
    const int value = 7;
    const ListNode only = {7, NULL};

    assert(array_find_first(NULL, 0, 7) == -1);
    assert(list_find_first(NULL, 7) == -1);
    assert(sorted_array_find_first(NULL, 0, 7) == -1);

    assert(array_find_first(&value, 1, 7) == 0);
    assert(array_find_first(&value, 1, 0) == -1);
    assert(list_find_first(&only, 7) == 0);
    assert(list_find_first(&only, 0) == -1);
    assert(sorted_array_find_first(&value, 1, 7) == 0);
    assert(sorted_array_find_first(&value, 1, 0) == -1);
    assert(sorted_array_find_first(&value, 1, 8) == -1);
}

static void test_sorted_search(void)
{
    const int values[] = {INT_MIN, -3, 1, 1, 1, 4, INT_MAX};
    const int equal_values[] = {4, 4, 4, 4};

    assert(sorted_array_find_first(values, 7, INT_MIN) == 0);
    assert(sorted_array_find_first(values, 7, 1) == 2);
    assert(sorted_array_find_first(values, 7, INT_MAX) == 6);
    assert(sorted_array_find_first(values, 7, 0) == -1);
    assert(sorted_array_find_first(equal_values, 4, 4) == 0);
    assert(sorted_array_find_first(equal_values, 4, 3) == -1);
    assert(sorted_array_find_first(equal_values, 4, 5) == -1);
}

int main(void)
{
    test_unsorted_search();
    test_empty_and_singleton_search();
    test_sorted_search();
}
