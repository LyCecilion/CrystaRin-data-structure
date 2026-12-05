#include <assert.h>

static void assert_seq_values(const SeqList *list, const int *expected, int count)
{
    assert(seq_length(list) == count);
    for (int i = 0; i < count; ++i)
    {
        int value;
        assert(seq_get(list, i, &value));
        assert(value == expected[i]);
    }
}

static void test_seq_operations(void)
{
    SeqList list;
    seq_init(&list);
    int value = 97;
    assert(!seq_get(&list, 0, &value));
    assert(value == 97);
    assert(!seq_get(&list, -1, &value));
    assert(value == 97);
    assert(!seq_delete_at(&list, 0));
    assert(seq_find_first(&list, 0) == -1);
    assert(!seq_insert_at(&list, 1, 5));
    assert(seq_insert_at(&list, 0, 5));
    assert_seq_values(&list, (const int[]){5}, 1);

    assert(seq_build(&list, (const int[]){1, 4, 4, 8}, 4));
    assert(seq_find_first(&list, 4) == 1);
    assert(seq_insert_at(&list, 1, 2));
    assert(seq_insert_at(&list, 5, 10));
    assert(!seq_insert_at(&list, -1, 99));
    assert(!seq_delete_at(&list, 6));
    assert(!seq_build(&list, NULL, -1));
    assert(!seq_build(&list, NULL, SEQ_CAPACITY + 1));
    assert_seq_values(&list, (const int[]){1, 2, 4, 4, 8, 10}, 6);
    assert(seq_delete_at(&list, 0));
    assert(seq_delete_at(&list, 2));
    assert(seq_delete_at(&list, 3));
    assert_seq_values(&list, (const int[]){2, 4, 8}, 3);

    const int full[SEQ_CAPACITY] = {[SEQ_CAPACITY - 1] = 11};
    assert(seq_build(&list, full, SEQ_CAPACITY));
    assert(!seq_insert_at(&list, 0, 12));
    assert(seq_length(&list) == SEQ_CAPACITY);
    assert(seq_get(&list, SEQ_CAPACITY - 1, &value) && value == 11);
    assert(seq_get(&list, 0, &value) && value == 0);
    assert(seq_delete_at(&list, SEQ_CAPACITY - 1));
    assert(seq_insert_at(&list, SEQ_CAPACITY - 1, 12));
    assert(seq_get(&list, SEQ_CAPACITY - 1, &value) && value == 12);
    assert(seq_build(&list, NULL, 0));
    assert(!seq_get(&list, 0, &value) && value == 12);
}

static void test_seq_bulk_operations(void)
{
    SeqList list;
    assert(seq_build(&list, (const int[]){8, 5, 5, 1, 1}, 5));
    seq_remove_all_sorted(&list, 6);
    assert_seq_values(&list, (const int[]){8, 5, 5, 1, 1}, 5);
    seq_remove_all_sorted(&list, 5);
    assert_seq_values(&list, (const int[]){8, 1, 1}, 3);
    seq_remove_all_sorted(&list, 1);
    assert_seq_values(&list, (const int[]){8}, 1);
    seq_remove_all_sorted(&list, 8);
    assert_seq_values(&list, NULL, 0);
    seq_unique_sorted(&list);
    assert_seq_values(&list, NULL, 0);
    assert(seq_build(&list, (const int[]){1, 1, 2, 3, 3}, 5));
    seq_unique_sorted(&list);
    assert_seq_values(&list, (const int[]){1, 2, 3}, 3);

    assert(seq_build(&list, (const int[]){4, 2, 4, 3, 2, 0, 4, 0}, 8));
    seq_remove_all(&list, 4);
    assert_seq_values(&list, (const int[]){2, 3, 2, 0, 0}, 5);
    seq_unique(&list);
    assert_seq_values(&list, (const int[]){2, 3, 0}, 3);
    assert(seq_build(&list, (const int[]){-1, -1}, 2));
    seq_remove_all(&list, -1);
    assert_seq_values(&list, NULL, 0);
    seq_unique(&list);
    assert_seq_values(&list, NULL, 0);

    const int mixed[] = {-8, 7, 0, -5, 4, -2, 7};
    int workspace[7];
    seq_partition_nonnegative_first_stable(&list, NULL);
    seq_partition_nonnegative_first(&list);
    assert_seq_values(&list, NULL, 0);
    assert(seq_build(&list, mixed, 7));
    seq_partition_nonnegative_first_stable(&list, workspace);
    assert_seq_values(&list, (const int[]){7, 0, 4, 7, -8, -5, -2}, 7);
    assert(seq_build(&list, mixed, 7));
    seq_partition_nonnegative_first(&list);
    assert(seq_length(&list) == 7);
    for (int i = 0; i < 7; ++i)
    {
        assert((list.data[i] >= 0) == (i < 4));
        int before = 0;
        int after = 0;
        for (int j = 0; j < 7; ++j)
        {
            before += mixed[j] == mixed[i];
            after += list.data[j] == mixed[i];
        }
        assert(before == after);
    }
    assert(seq_build(&list, (const int[]){-8, -5, -2}, 3));
    seq_partition_nonnegative_first(&list);
    assert_seq_values(&list, (const int[]){-8, -5, -2}, 3);
    assert(seq_build(&list, (const int[]){0, 7}, 2));
    seq_partition_nonnegative_first(&list);
    assert_seq_values(&list, (const int[]){0, 7}, 2);
}

static void assert_list_values(const ListNode *first, const int *expected, int count)
{
    for (int i = 0; i < count; ++i)
    {
        assert(first != NULL);
        assert(first->value == expected[i]);
        first = first->next;
    }
    assert(first == NULL);
}

static void assert_list_nodes(const ListNode *first, ListNode *const *expected, int count)
{
    for (int i = 0; i < count; ++i)
    {
        assert(first == expected[i]);
        first = first->next;
    }
    assert(first == NULL);
}

static void test_list_builders(void)
{
    const int values[] = {2, 0, -2};
    ListNode *first = NULL;
    assert(!list_build_front(&first, NULL, -1));
    assert(!list_build_back(&first, NULL, -1));
    assert(first == NULL);
    assert(list_build_front(&first, NULL, 0));
    assert(first == NULL);
    assert(list_build_front(&first, values, 3));
    assert_list_values(first, (const int[]){-2, 0, 2}, 3);
    list_clear(&first);
    assert(first == NULL);
    assert(list_build_back(&first, values, 3));
    assert_list_values(first, values, 3);
    list_clear(&first);

    ListNode sentinel = {.value = 41};
    assert(list_build_back(&sentinel.next, NULL, 0));
    assert(list_length(&sentinel) == 0);
    assert(list_build_back(&sentinel.next, values, 3));
    assert_list_values(sentinel.next, values, 3);
    list_clear(&sentinel.next);
    assert(list_build_front(&sentinel.next, values, 3));
    assert_list_values(sentinel.next, (const int[]){-2, 0, 2}, 3);
    list_clear(&sentinel.next);
    assert(sentinel.next == NULL && sentinel.value == 41);
}

static void test_list_operations(void)
{
    ListNode sentinel = {.value = 11};
    assert(list_find_first(&sentinel, 11) == NULL);
    assert(list_at(&sentinel, 0) == NULL);
    assert(!list_delete_at(&sentinel, 0));
    assert(!list_insert_at(&sentinel, 1, 8));
    assert(list_insert_at(&sentinel, 0, 4));
    ListNode *first_four = sentinel.next;
    assert(list_insert_at(&sentinel, 1, 8));
    ListNode *eight = first_four->next;
    assert(list_insert_after(first_four, 4));
    ListNode *second_four = first_four->next;
    assert(list_find_first(&sentinel, 4) == first_four);
    assert(list_at(&sentinel, 1) == second_four);
    assert(list_at(&sentinel, -1) == NULL);
    assert(list_at(&sentinel, 3) == NULL);

    ListNode outsider = {.value = 4};
    assert(!list_insert_before(&sentinel, &outsider, 0));
    assert(!list_insert_before(&sentinel, &sentinel, 0));
    assert(!list_insert_before(&sentinel, NULL, 0));
    assert(!list_delete_node(&sentinel, &outsider));
    assert(!list_delete_node(&sentinel, NULL));
    assert(!list_delete_at(&sentinel, -1));
    assert(!list_delete_at(&sentinel, 3));
    assert(!list_insert_at(&sentinel, 4, 0));
    assert_list_nodes(sentinel.next, (ListNode *[]){first_four, second_four, eight}, 3);

    assert(list_insert_before(&sentinel, first_four, 3));
    ListNode *three = sentinel.next;
    assert(three->next == first_four && three->value == 3 && first_four->value == 4);
    assert(list_insert_sorted(&sentinel, 4));
    ListNode *third_four = second_four->next;
    assert(third_four->value == 4);
    assert_list_nodes(sentinel.next,
                      (ListNode *[]){three, first_four, second_four, third_four, eight}, 5);
    assert(list_delete_node(&sentinel, second_four));
    assert(list_delete_at(&sentinel, 0));
    assert(list_delete_at(&sentinel, 2));
    assert_list_nodes(sentinel.next, (ListNode *[]){first_four, third_four}, 2);
    assert(list_length(&sentinel) == 2);
    list_clear(&sentinel.next);
    assert(list_insert_sorted(&sentinel, 7));
    assert(list_delete_node(&sentinel, sentinel.next));
    assert(sentinel.next == NULL);
}

static void test_list_partition(void)
{
    ListNode sentinel = {0};
    list_partition_nonnegative_first(&sentinel);
    assert(sentinel.next == NULL);
    assert(list_build_back(&sentinel.next, (const int[]){0, -2, -5, 3, -2, 0, -9}, 7));
    ListNode *nodes[7];
    for (int i = 0; i < 7; ++i)
    {
        nodes[i] = list_at(&sentinel, i);
        assert(nodes[i] != NULL);
    }
    list_partition_nonnegative_first(&sentinel);
    assert_list_nodes(
        sentinel.next,
        (ListNode *[]){nodes[0], nodes[3], nodes[5], nodes[1], nodes[2], nodes[4], nodes[6]}, 7);
    assert_list_values(sentinel.next, (const int[]){0, 3, 0, -2, -5, -2, -9}, 7);
    list_partition_nonnegative_first(&sentinel);
    assert_list_nodes(
        sentinel.next,
        (ListNode *[]){nodes[0], nodes[3], nodes[5], nodes[1], nodes[2], nodes[4], nodes[6]}, 7);
    list_clear(&sentinel.next);

    assert(list_build_back(&sentinel.next, (const int[]){-5, -1}, 2));
    ListNode *first = sentinel.next;
    ListNode *last = first->next;
    list_partition_nonnegative_first(&sentinel);
    assert_list_nodes(sentinel.next, (ListNode *[]){first, last}, 2);
    list_clear(&sentinel.next);
    assert(list_build_back(&sentinel.next, (const int[]){0, 4}, 2));
    first = sentinel.next;
    last = first->next;
    list_partition_nonnegative_first(&sentinel);
    assert_list_nodes(sentinel.next, (ListNode *[]){first, last}, 2);
    list_clear(&sentinel.next);
    assert(list_build_front(&sentinel.next, (const int[]){-1}, 1));
    first = sentinel.next;
    list_partition_nonnegative_first(&sentinel);
    assert_list_nodes(sentinel.next, (ListNode *[]){first}, 1);
    list_clear(&sentinel.next);
}

static void test_list_split_and_cycle(void)
{
    ListNode odd = {0};
    ListNode even = {0};
    list_split_odd_even(&odd, &even);
    assert(odd.next == NULL && even.next == NULL);
    assert(list_build_back(&odd.next, (const int[]){2}, 1));
    ListNode *only = odd.next;
    list_split_odd_even(&odd, &even);
    assert(odd.next == only && only->next == NULL && even.next == NULL);
    list_clear(&odd.next);
    assert(list_build_back(&odd.next, (const int[]){2, 1, 2, 1, 2}, 5));
    ListNode *nodes[5];
    for (int i = 0; i < 5; ++i)
    {
        nodes[i] = list_at(&odd, i);
        assert(nodes[i] != NULL);
    }
    list_split_odd_even(&odd, &even);
    assert_list_nodes(odd.next, (ListNode *[]){nodes[0], nodes[2], nodes[4]}, 3);
    assert_list_nodes(even.next, (ListNode *[]){nodes[1], nodes[3]}, 2);
    list_clear(&odd.next);
    list_clear(&even.next);
    assert(list_build_back(&odd.next, (const int[]){9, 8}, 2));
    ListNode *odd_first = odd.next;
    ListNode *even_first = odd_first->next;
    list_split_odd_even(&odd, &even);
    assert_list_nodes(odd.next, (ListNode *[]){odd_first}, 1);
    assert_list_nodes(even.next, (ListNode *[]){even_first}, 1);
    list_clear(&odd.next);
    list_clear(&even.next);

    assert(!list_has_cycle(NULL));
    ListNode third = {.value = 7};
    ListNode second = {.value = 7, .next = &third};
    ListNode first = {.value = 7, .next = &second};
    assert(!list_has_cycle(&third));
    assert(!list_has_cycle(&first));
    third.next = &second;
    assert(list_has_cycle(&first));
    assert(first.next == &second && second.next == &third && third.next == &second);
    third.next = &third;
    assert(list_has_cycle(&third));
}

static void test_circular_list_operations(void)
{
    CircularList dest;
    CircularList source;
    ListNode dest_sentinel = {0};
    ListNode source_sentinel = {0};
    circular_list_init(&dest, &dest_sentinel);
    circular_list_init(&source, &source_sentinel);
    circular_list_append(&dest, &source);
    assert(dest.tail == &dest_sentinel && dest_sentinel.next == &dest_sentinel);
    assert(circular_list_push_back(&source, 8));
    ListNode *eight = source.tail;
    assert(source_sentinel.next == eight && eight->next == &source_sentinel);
    circular_list_append(&dest, &source);
    assert(dest.tail == eight && dest_sentinel.next == eight && eight->next == &dest_sentinel);
    assert(source.tail == &source_sentinel && source_sentinel.next == &source_sentinel);
    circular_list_append(&dest, &source);
    assert(dest.tail == eight && eight->next == &dest_sentinel);

    assert(circular_list_push_back(&source, 8));
    ListNode *first = source.tail;
    assert(circular_list_push_back(&source, 9));
    ListNode *last = source.tail;
    circular_list_append(&dest, &source);
    assert(dest_sentinel.next == eight && eight->next == first && first->next == last);
    assert(dest.tail == last && last->next == &dest_sentinel && last->value == 9);
    assert(source.tail == &source_sentinel && source_sentinel.next == &source_sentinel);
    circular_list_clear(&source);
    circular_list_clear(&dest);
    assert(dest.tail == &dest_sentinel && dest_sentinel.next == &dest_sentinel);
    assert(circular_list_push_back(&dest, 10));
    assert(dest_sentinel.next == dest.tail && dest.tail->next == &dest_sentinel);
    circular_list_clear(&dest);
}

static void assert_dlist_nodes(const DListNode *sentinel, DListNode *const *expected, int count)
{
    const DListNode *node = sentinel;
    for (int i = 0; i < count; ++i)
    {
        assert(node->next == expected[i]);
        assert(expected[i]->prev == node);
        node = expected[i];
    }
    assert(node->next == sentinel && sentinel->prev == node);
}

static void test_dlist_operations(void)
{
    DListNode sentinel = {0};
    dlist_init(&sentinel);
    assert_dlist_nodes(&sentinel, NULL, 0);
    assert(dlist_insert_before(&sentinel, 2));
    DListNode *two = sentinel.next;
    assert_dlist_nodes(&sentinel, (DListNode *[]){two}, 1);
    assert(dlist_insert_before(two, 1));
    DListNode *one = two->prev;
    assert(dlist_insert_after(one, 3));
    DListNode *three = one->next;
    assert(dlist_insert_after(two, 4));
    DListNode *four = two->next;
    assert_dlist_nodes(&sentinel, (DListNode *[]){one, three, two, four}, 4);
    assert(one->value == 1 && three->value == 3 && two->value == 2 && four->value == 4);
    dlist_delete_node(three);
    assert_dlist_nodes(&sentinel, (DListNode *[]){one, two, four}, 3);
    dlist_delete_node(one);
    dlist_delete_node(four);
    assert_dlist_nodes(&sentinel, (DListNode *[]){two}, 1);
    dlist_delete_node(two);
    assert_dlist_nodes(&sentinel, NULL, 0);
    assert(dlist_insert_after(&sentinel, 5));
    assert(dlist_insert_before(&sentinel, 6));
    dlist_clear(&sentinel);
    assert_dlist_nodes(&sentinel, NULL, 0);
}

int main(void)
{
    test_seq_operations();
    test_seq_bulk_operations();
    test_list_builders();
    test_list_operations();
    test_list_partition();
    test_list_split_and_cycle();
    test_circular_list_operations();
    test_dlist_operations();
    return 0;
}
