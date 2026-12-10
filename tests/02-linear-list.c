#include <assert.h>
#include <limits.h>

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

static void assert_circular_dlist_nodes(const CircularDListNode *sentinel,
                                        CircularDListNode *const *expected, int count)
{
    const CircularDListNode *node = sentinel;
    for (int i = 0; i < count; ++i)
    {
        assert(node->next == expected[i]);
        assert(expected[i]->prev == node);
        node = expected[i];
    }
    assert(node->next == sentinel && sentinel->prev == node);
}

static void test_circular_dlist_operations(void)
{
    CircularDListNode sentinel = {0};
    circular_dlist_init(&sentinel);
    assert_circular_dlist_nodes(&sentinel, NULL, 0);
    assert(circular_dlist_insert_before(&sentinel, 2));
    CircularDListNode *two = sentinel.next;
    assert_circular_dlist_nodes(&sentinel, (CircularDListNode *[]){two}, 1);
    assert(circular_dlist_insert_before(two, 1));
    CircularDListNode *one = two->prev;
    assert(circular_dlist_insert_after(one, 3));
    CircularDListNode *three = one->next;
    assert(circular_dlist_insert_after(two, 4));
    CircularDListNode *four = two->next;
    assert_circular_dlist_nodes(&sentinel, (CircularDListNode *[]){one, three, two, four}, 4);
    assert(one->value == 1 && three->value == 3 && two->value == 2 && four->value == 4);
    circular_dlist_delete_node(three);
    assert_circular_dlist_nodes(&sentinel, (CircularDListNode *[]){one, two, four}, 3);
    circular_dlist_delete_node(one);
    circular_dlist_delete_node(four);
    assert_circular_dlist_nodes(&sentinel, (CircularDListNode *[]){two}, 1);
    circular_dlist_delete_node(two);
    assert_circular_dlist_nodes(&sentinel, NULL, 0);
    assert(circular_dlist_insert_after(&sentinel, 5));
    assert(circular_dlist_insert_before(&sentinel, 6));
    circular_dlist_clear(&sentinel);
    assert_circular_dlist_nodes(&sentinel, NULL, 0);
}

static void test_list_reverse_and_merge(void)
{
    ListNode sentinel = {0};
    list_reverse(&sentinel);
    assert(sentinel.next == NULL);
    assert(list_build_back(&sentinel.next, (const int[]){1}, 1));
    ListNode *only = sentinel.next;
    list_reverse(&sentinel);
    assert_list_nodes(sentinel.next, (ListNode *[]){only}, 1);
    list_clear(&sentinel.next);

    assert(list_build_back(&sentinel.next, (const int[]){1, 2, 3}, 3));
    ListNode *nodes[3];
    for (int i = 0; i < 3; ++i)
    {
        nodes[i] = list_at(&sentinel, i);
        assert(nodes[i] != NULL);
    }
    list_reverse(&sentinel);
    assert_list_nodes(sentinel.next, (ListNode *[]){nodes[2], nodes[1], nodes[0]}, 3);
    list_reverse(&sentinel);
    assert_list_nodes(sentinel.next, (ListNode *[]){nodes[0], nodes[1], nodes[2]}, 3);
    list_clear(&sentinel.next);

    ListNode left = {0};
    ListNode right = {0};
    list_merge_sorted(&left, &right);
    assert(left.next == NULL && right.next == NULL);
    assert(list_build_back(&left.next, (const int[]){1, 4, 6}, 3));
    list_merge_sorted(&left, &right);
    assert_list_values(left.next, (const int[]){1, 4, 6}, 3);
    assert(list_build_back(&right.next, (const int[]){2, 4, 5, 7}, 4));
    list_merge_sorted(&left, &right);
    assert_list_values(left.next, (const int[]){1, 2, 4, 4, 5, 6, 7}, 7);
    assert(right.next == NULL);
    list_clear(&left.next);
    assert(list_build_back(&right.next, (const int[]){0, 9}, 2));
    list_merge_sorted(&left, &right);
    assert_list_values(left.next, (const int[]){0, 9}, 2);
    assert(right.next == NULL);
    list_clear(&left.next);
}

static void test_seq_merge_intersect_rotate(void)
{
    SeqList a;
    SeqList b;
    SeqList out;
    assert(seq_build(&a, (const int[]){1, 3, 5}, 3));
    assert(seq_build(&b, (const int[]){2, 3, 6}, 3));
    assert(seq_merge_sorted(&a, &b, &out));
    assert_seq_values(&out, (const int[]){1, 2, 3, 3, 5, 6}, 6);
    assert(seq_build(&a, NULL, 0));
    assert(seq_merge_sorted(&a, &b, &out));
    assert_seq_values(&out, (const int[]){2, 3, 6}, 3);
    assert(seq_build(&b, NULL, 0));
    assert(seq_merge_sorted(&a, &b, &out));
    assert_seq_values(&out, NULL, 0);

    const int zeros[SEQ_CAPACITY] = {0};
    SeqList full;
    assert(seq_build(&full, zeros, SEQ_CAPACITY));
    assert(seq_build(&b, (const int[]){2}, 1));
    assert(!seq_merge_sorted(&full, &b, &out));
    assert_seq_values(&out, NULL, 0);

    assert(seq_build(&a, (const int[]){1, 1, 2, 5}, 4));
    assert(seq_build(&b, (const int[]){1, 2, 2, 7}, 4));
    seq_intersect_sorted(&a, &b);
    assert_seq_values(&a, (const int[]){1, 2}, 2);
    assert_seq_values(&b, (const int[]){1, 2, 2, 7}, 4);
    assert(seq_build(&a, (const int[]){1, 3}, 2));
    assert(seq_build(&b, (const int[]){2, 4}, 2));
    seq_intersect_sorted(&a, &b);
    assert_seq_values(&a, NULL, 0);
    seq_intersect_sorted(&a, &b);
    assert_seq_values(&a, NULL, 0);

    assert(seq_build(&a, (const int[]){1, 2, 3, 4, 5}, 5));
    seq_rotate_left(&a, 0);
    assert_seq_values(&a, (const int[]){1, 2, 3, 4, 5}, 5);
    seq_rotate_left(&a, 2);
    assert_seq_values(&a, (const int[]){3, 4, 5, 1, 2}, 5);
    seq_rotate_left(&a, 5);
    assert_seq_values(&a, (const int[]){3, 4, 5, 1, 2}, 5);
    seq_rotate_left(&a, 7);
    assert_seq_values(&a, (const int[]){5, 1, 2, 3, 4}, 5);
    assert(seq_build(&a, (const int[]){9}, 1));
    seq_rotate_left(&a, 3);
    assert_seq_values(&a, (const int[]){9}, 1);
    seq_init(&a);
    seq_rotate_left(&a, 4);
    assert_seq_values(&a, NULL, 0);
}

static void test_josephus(void)
{
    assert(josephus_survivor(1, 3) == 1);
    assert(josephus_survivor(5, 1) == 5);
    assert(josephus_survivor(5, 2) == 3);
    assert(josephus_survivor(5, 3) == 4);
    assert(josephus_survivor(7, 3) == 4);
    assert(josephus_survivor(10, 2) == 5);
    assert(josephus_survivor(3, INT_MAX) == (1 + INT_MAX % 3) % 3 + 1);
}

static void test_list_common_and_cycle_entry(void)
{
    ListNode shared_tail = {.value = 8};
    ListNode shared = {.value = 7, .next = &shared_tail};
    ListNode a_second = {.value = 6, .next = &shared};
    ListNode a_first = {.value = 5, .next = &a_second};
    ListNode b_first = {.value = 4, .next = &shared};
    assert(list_first_common(&a_first, &b_first) == &shared);
    assert(list_first_common(&b_first, &a_first) == &shared);
    assert(list_first_common(&a_first, &a_second) == &a_second);
    assert(list_first_common(&a_first, NULL) == NULL);
    assert(list_first_common(NULL, NULL) == NULL);

    ListNode lone_a = {.value = 1};
    ListNode lone_b = {.value = 2};
    assert(list_first_common(&lone_a, &lone_b) == NULL);

    assert(list_cycle_entry(NULL) == NULL);
    ListNode fourth = {.value = 4};
    ListNode third = {.value = 3, .next = &fourth};
    ListNode second = {.value = 2, .next = &third};
    ListNode first = {.value = 1, .next = &second};
    assert(list_cycle_entry(&first) == NULL);
    fourth.next = &second;
    assert(list_cycle_entry(&first) == &second);
    assert(list_cycle_entry(&second) == &second);
    fourth.next = &fourth;
    assert(list_cycle_entry(&first) == &fourth);
    ListNode self = {.value = 1};
    self.next = &self;
    assert(list_cycle_entry(&self) == &self);
    fourth.next = NULL;
    assert(list_cycle_entry(&first) == NULL);
}

static void test_static_list(void)
{
    StaticList list;
    static_list_init(&list);
    assert(list.length == 0 && list.free_head == 1);
    assert(static_list_find_first(&list, 3) == -1);
    assert(!static_list_delete_after(&list, 0));

    assert(static_list_insert_after(&list, 0, 4));
    int four = static_list_find_first(&list, 4);
    assert(four == 1);
    assert(static_list_insert_after(&list, 0, 2));
    assert(static_list_insert_after(&list, four, 7));
    assert(list.length == 3);
    assert(static_list_find_first(&list, 2) == 2);
    assert(static_list_find_first(&list, 7) == 3);

    assert(static_list_delete_after(&list, 0));
    assert(static_list_find_first(&list, 2) == -1);
    assert(static_list_find_first(&list, 7) == 3);
    assert(list.length == 2);

    assert(static_list_insert_after(&list, 0, 9));
    assert(static_list_find_first(&list, 9) == 2);
    assert(list.length == 3);

    StaticList full;
    static_list_init(&full);
    for (int i = 0; i < STATIC_CAPACITY - 1; ++i)
    {
        assert(static_list_insert_after(&full, 0, i));
    }
    assert(!static_list_insert_after(&full, 0, 1));
    assert(full.free_head == 0 && full.length == STATIC_CAPACITY - 1);
}

static void test_thinking_exercises(void)
{
    ListNode sentinel = {0};
    assert(list_nth_from_end(&sentinel, 1) == NULL);
    assert(list_nth_from_end(&sentinel, 0) == NULL);
    assert(list_middle_first(&sentinel) == NULL);
    list_swap_pairs(&sentinel);
    list_partition_by_value(&sentinel, 0);
    assert(sentinel.next == NULL);

    ListNode *nodes[6];
    assert(list_build_back(&sentinel.next, (const int[]){4, 7, 9, 2}, 4));
    for (int i = 0; i < 4; ++i)
    {
        nodes[i] = list_at(&sentinel, i);
        assert(nodes[i] != NULL);
    }
    assert(list_nth_from_end(&sentinel, 0) == NULL);
    assert(list_nth_from_end(&sentinel, -2) == NULL);
    assert(list_nth_from_end(&sentinel, 1) == nodes[3]);
    assert(list_nth_from_end(&sentinel, 2) == nodes[2]);
    assert(list_nth_from_end(&sentinel, 4) == nodes[0]);
    assert(list_nth_from_end(&sentinel, 5) == NULL);
    assert(list_middle_first(&sentinel) == nodes[1]);
    list_swap_pairs(&sentinel);
    assert_list_nodes(sentinel.next, (ListNode *[]){nodes[1], nodes[0], nodes[3], nodes[2]}, 4);
    list_swap_pairs(&sentinel);
    assert_list_nodes(sentinel.next, (ListNode *[]){nodes[0], nodes[1], nodes[2], nodes[3]}, 4);
    list_clear(&sentinel.next);

    assert(list_build_back(&sentinel.next, (const int[]){1, 2, 3, 4, 5}, 5));
    for (int i = 0; i < 5; ++i)
    {
        nodes[i] = list_at(&sentinel, i);
        assert(nodes[i] != NULL);
    }
    assert(list_middle_first(&sentinel) == nodes[2]);
    list_swap_pairs(&sentinel);
    assert_list_nodes(sentinel.next,
                      (ListNode *[]){nodes[1], nodes[0], nodes[3], nodes[2], nodes[4]}, 5);
    list_clear(&sentinel.next);

    assert(list_build_back(&sentinel.next, (const int[]){1, 2}, 2));
    ListNode *pair_first = sentinel.next;
    assert(list_middle_first(&sentinel) == pair_first);
    list_swap_pairs(&sentinel);
    assert_list_values(sentinel.next, (const int[]){2, 1}, 2);
    list_clear(&sentinel.next);

    assert(list_build_back(&sentinel.next, (const int[]){7}, 1));
    ListNode *only = sentinel.next;
    assert(list_middle_first(&sentinel) == only);
    assert(list_nth_from_end(&sentinel, 1) == only);
    assert(list_nth_from_end(&sentinel, 2) == NULL);
    list_swap_pairs(&sentinel);
    assert_list_nodes(sentinel.next, (ListNode *[]){only}, 1);
    list_clear(&sentinel.next);

    assert(list_build_back(&sentinel.next, (const int[]){5, -3, 2, -1, 0, 4}, 6));
    for (int i = 0; i < 6; ++i)
    {
        nodes[i] = list_at(&sentinel, i);
        assert(nodes[i] != NULL);
    }
    list_partition_by_value(&sentinel, 0);
    assert_list_nodes(sentinel.next,
                      (ListNode *[]){nodes[1], nodes[3], nodes[0], nodes[2], nodes[4], nodes[5]},
                      6);
    assert_list_values(sentinel.next, (const int[]){-3, -1, 5, 2, 0, 4}, 6);
    list_clear(&sentinel.next);

    assert(list_build_back(&sentinel.next, (const int[]){-1, -2, -3}, 3));
    list_partition_by_value(&sentinel, 0);
    assert_list_values(sentinel.next, (const int[]){-1, -2, -3}, 3);
    list_clear(&sentinel.next);
    assert(list_build_back(&sentinel.next, (const int[]){1, 2, 3}, 3));
    list_partition_by_value(&sentinel, 0);
    assert_list_values(sentinel.next, (const int[]){1, 2, 3}, 3);
    list_clear(&sentinel.next);

    SeqList list;
    assert(seq_build(&list, (const int[]){3, 2, 4, 1}, 4));
    seq_parity_align(&list);
    assert_seq_values(&list, (const int[]){2, 3, 4, 1}, 4);
    assert(seq_build(&list, (const int[]){2, 1, 4, 3}, 4));
    seq_parity_align(&list);
    assert_seq_values(&list, (const int[]){2, 1, 4, 3}, 4);
    assert(seq_build(&list, (const int[]){1, 3, 5, 2, 4, 6}, 6));
    seq_parity_align(&list);
    for (int i = 0; i < 6; ++i)
    {
        assert((list.data[i] % 2 != 0) == (i % 2 != 0));
    }
    assert(seq_length(&list) == 6);
    seq_init(&list);
    seq_parity_align(&list);
    assert_seq_values(&list, NULL, 0);
}

static void test_list_max_twin_sum(void)
{
    const struct
    {
        int count;
        int values[4];
        bool valid;
        int expected;
    } cases[] = {
        {0, {0}, false, 0},
        {1, {7}, false, 0},
        {3, {1, 2, 3}, false, 0},
        {4, {-8, -3, -2, -4}, true, -5},
        {2, {INT_MIN, 0}, true, INT_MIN},
        {2, {INT_MAX, 0}, true, INT_MAX},
        {4, {INT_MAX, 0, 0, 1}, false, 0},
        {4, {0, INT_MIN, -1, 0}, false, 0},
    };

    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i)
    {
        ListNode sentinel = {0};
        int count = cases[i].count;
        assert(list_build_back(&sentinel.next, cases[i].values, count));
        ListNode *original[4];
        for (int j = 0; j < count; ++j)
        {
            original[j] = list_at(&sentinel, j);
        }
        int sum = 17;
        assert(list_max_twin_sum(&sentinel, &sum) == cases[i].valid);
        assert(sum == (cases[i].valid ? cases[i].expected : 17));
        assert_list_nodes(sentinel.next, original, count);
        assert_list_values(sentinel.next, cases[i].values, count);
        list_clear(&sentinel.next);
    }
}

static void test_list_reorder_ends(void)
{
    for (int count = 0; count <= 5; ++count)
    {
        ListNode sentinel = {0};
        assert(list_build_back(&sentinel.next, (const int[]){1, 2, 3, 4, 5}, count));
        ListNode *expected[5];
        for (int i = 0; i < count; ++i)
        {
            int index = i % 2 == 0 ? i / 2 : count - 1 - i / 2;
            expected[i] = list_at(&sentinel, index);
        }
        list_reorder_ends(&sentinel);
        assert_list_nodes(sentinel.next, expected, count);
        list_clear(&sentinel.next);
    }
}

static PolynomialTerm *new_test_term(int coefficient, int exponent, PolynomialTerm *next)
{
    PolynomialTerm *term = malloc(sizeof *term);
    assert(term != NULL);
    *term = (PolynomialTerm){.coefficient = coefficient, .exponent = exponent, .next = next};
    return term;
}

static void test_polynomial_add(void)
{
    PolynomialTerm *a4 = new_test_term(4, 4, NULL);
    PolynomialTerm *a0 = new_test_term(2, 0, new_test_term(3, 2, a4));
    PolynomialTerm *b5 = new_test_term(1, 5, NULL);
    PolynomialTerm *b1 = new_test_term(5, 1, new_test_term(-3, 2, b5));
    PolynomialTerm a = {.next = a0};
    PolynomialTerm b = {.next = b1};
    polynomial_add(&a, &b);
    assert(a.next == a0 && a0->next == b1 && b1->next == a4 && a4->next == b5);
    assert(b5->next == NULL && b.next == NULL);
    assert(a0->coefficient == 2 && b1->coefficient == 5);
    assert(a4->coefficient == 4 && b5->coefficient == 1);
    polynomial_clear(&a);
    assert(a.next == NULL);

    PolynomialTerm *negative = new_test_term(INT_MIN + 1, 1, new_test_term(7, 3, NULL));
    PolynomialTerm *positive = new_test_term(INT_MAX - 1, 0, negative);
    a.next = positive;
    b.next = new_test_term(1, 0, new_test_term(-1, 1, NULL));
    polynomial_add(&a, &b);
    assert(a.next == positive && positive->coefficient == INT_MAX);
    assert(positive->next == negative && negative->coefficient == INT_MIN);
    assert(negative->next->coefficient == 7 && negative->next->next == NULL && b.next == NULL);
    polynomial_clear(&a);

    a.next = new_test_term(9, 2, NULL);
    b.next = new_test_term(-9, 2, NULL);
    polynomial_add(&a, &b);
    assert(a.next == NULL && b.next == NULL);

    PolynomialTerm *only = new_test_term(6, 1, NULL);
    b.next = only;
    polynomial_add(&a, &b);
    assert(a.next == only && only->next == NULL && b.next == NULL);
    polynomial_add(&a, &b);
    assert(a.next == only && only->next == NULL && b.next == NULL);
    polynomial_clear(&a);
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
    test_circular_dlist_operations();
    test_list_reverse_and_merge();
    test_seq_merge_intersect_rotate();
    test_josephus();
    test_list_common_and_cycle_entry();
    test_static_list();
    test_thinking_exercises();
    test_list_max_twin_sum();
    test_list_reorder_ends();
    test_polynomial_add();
    return 0;
}
