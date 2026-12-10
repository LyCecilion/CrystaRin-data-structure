#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int *data;
    int length;
} SeqList;

static bool read_list(SeqList *list)
{
    if (scanf("%d", &list->length) != 1 || list->length < 0)
    {
        return false;
    }
    if (list->length == 0)
    {
        return true;
    }

    list->data = calloc((size_t)list->length, sizeof *list->data);
    if (list->data == NULL)
    {
        return false;
    }
    for (int i = 0; i < list->length; ++i)
    {
        if (scanf("%d", &list->data[i]) != 1)
        {
            return false;
        }
    }
    return true;
}

static void delete_intersection(SeqList *a, const SeqList *b, const SeqList *c)
{
    int write = 0;
    int j = 0;
    int k = 0;
    for (int i = 0; i < a->length; ++i)
    {
        int value = a->data[i];
        while (j < b->length && b->data[j] < value)
        {
            ++j;
        }
        while (k < c->length && c->data[k] < value)
        {
            ++k;
        }

        if (j == b->length || b->data[j] != value || k == c->length || c->data[k] != value)
        {
            a->data[write++] = value;
        }
    }
    a->length = write;
}

static void print_list(const SeqList *list)
{
    if (list->length == 0)
    {
        puts("EMPTY");
        return;
    }
    for (int i = 0; i < list->length; ++i)
    {
        printf("%s%d", i == 0 ? "" : " ", list->data[i]);
    }
    putchar('\n');
}

int main(void)
{
    SeqList a = {0};
    SeqList b = {0};
    SeqList c = {0};
    bool ok = read_list(&a) && read_list(&b) && read_list(&c);
    if (ok)
    {
        delete_intersection(&a, &b, &c);
        print_list(&a);
    }
    free(a.data);
    free(b.data);
    free(c.data);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
