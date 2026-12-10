#include <assert.h>

static void test_tridiagonal_get(void)
{
    const int singleton[] = {17};
    assert(tridiagonal_get(singleton, 0, 0) == 17);

    const int data[] = {5, -1, 8, 0, 7, 6, -3, 4, 2, 9};
    const int dense[4][4] = {{5, -1, 0, 0}, {8, 0, 7, 0}, {0, 6, -3, 4}, {0, 0, 2, 9}};
    for (int row = 0; row < 4; ++row)
    {
        for (int column = 0; column < 4; ++column)
        {
            assert(tridiagonal_get(data, row, column) == dense[row][column]);
        }
    }
}

static void assert_same_entries(const SparseTriples *actual, const SparseTriples *expected)
{
    assert(actual->rows == expected->rows);
    assert(actual->columns == expected->columns);
    assert(actual->length == expected->length);
    for (int i = 0; i < expected->length; ++i)
    {
        assert(actual->entries[i].row == expected->entries[i].row);
        assert(actual->entries[i].column == expected->entries[i].column);
        assert(actual->entries[i].value == expected->entries[i].value);
    }
}

static void test_sparse_transpose(void)
{
    const SparseTriples source = {
        .rows = 4,
        .columns = 5,
        .length = 5,
        .entries = {{0, 1, 7}, {0, 4, -3}, {1, 1, 4}, {2, 0, 9}, {2, 4, 6}},
    };
    const SparseTriples expected = {
        .rows = 5,
        .columns = 4,
        .length = 5,
        .entries = {{0, 2, 9}, {1, 0, 7}, {1, 1, 4}, {4, 0, -3}, {4, 2, 6}},
    };
    SparseTriples target;
    assert(sparse_transpose(&source, &target));
    assert_same_entries(&target, &expected);
    SparseTriples restored;
    assert(sparse_transpose(&target, &restored));
    assert_same_entries(&restored, &source);

    const SparseTriples empty = {.rows = 4, .columns = 0};
    assert(sparse_transpose(&empty, &target));
    assert(target.rows == 0 && target.columns == 4 && target.length == 0);

    const SparseTriples wide = {
        .rows = 1,
        .columns = SPARSE_CAPACITY + 1,
        .length = 1,
        .entries = {{0, SPARSE_CAPACITY, -8}},
    };
    assert(sparse_transpose(&wide, &target));
    assert(target.length == 1 && target.rows == SPARSE_CAPACITY + 1 && target.columns == 1);
    assert(target.entries[0].row == SPARSE_CAPACITY && target.entries[0].column == 0 &&
           target.entries[0].value == -8);
}

static GListValue atom(int value)
{
    return (GListValue){.kind = GLIST_ATOM, .data.atom = value};
}

static GListValue sublist(GList *list)
{
    return (GListValue){.kind = GLIST_SUBLIST, .data.list = list};
}

static void test_generalized_list(void)
{
    GList *list = NULL;
    assert(glist_length(list) == 0 && glist_depth(list) == 1);
    assert(glist_head(list) == NULL);
    GListValue value = atom(27);
    assert(!glist_pop_front(&list, &value));
    assert(value.kind == GLIST_ATOM && value.data.atom == 27);

    assert(glist_push_front(&list, sublist(NULL)));
    const GList *tail = list;
    assert(!glist_tail(NULL, &tail));
    assert(tail == list);
    assert(glist_tail(list, &tail) && tail == NULL);
    assert(glist_length(list) == 1 && glist_depth(list) == 2);
    assert(glist_head(list)->kind == GLIST_SUBLIST && glist_head(list)->data.list == NULL);

    GList *nested = NULL;
    assert(glist_push_front(&nested, atom(9)));
    assert(glist_push_front(&nested, sublist(list)));
    list = NULL;
    assert(glist_push_front(&list, sublist(nested)));
    assert(glist_push_front(&list, atom(-4)));
    assert(glist_length(list) == 2 && glist_depth(list) == 4);
    assert(glist_head(list)->kind == GLIST_ATOM && glist_head(list)->data.atom == -4);
    assert(glist_tail(list, &tail) && glist_length(tail) == 1);
    assert(glist_head(tail)->kind == GLIST_SUBLIST && glist_head(tail)->data.list == nested);

    assert(glist_pop_front(&list, &value));
    assert(value.kind == GLIST_ATOM && value.data.atom == -4);
    assert(glist_pop_front(&list, &value));
    assert(list == NULL && value.kind == GLIST_SUBLIST && value.data.list == nested);
    assert(glist_length(value.data.list) == 2 && glist_depth(value.data.list) == 3);
    assert(glist_tail(value.data.list, &tail));
    assert(glist_head(tail)->kind == GLIST_ATOM && glist_head(tail)->data.atom == 9);
    glist_clear(&value.data.list);
    assert(value.data.list == NULL);
}

int main(void)
{
    test_tridiagonal_get();
    test_sparse_transpose();
    test_generalized_list();
    return 0;
}
