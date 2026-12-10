#include <stdio.h>
#include <stdlib.h>

enum
{
    CAPACITY = 1024
};

typedef struct
{
    int data[CAPACITY];
    int length;
} ArrayList;

static void print_list(const ArrayList *list)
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

static void deduplicate_list(ArrayList *list)
{
    if (list->length == 0)
    {
        return;
    }

    int kept = 1;
    for (int i = 1; i < list->length; ++i)
    {
        if (list->data[i] != list->data[kept - 1])
        {
            list->data[kept] = list->data[i];
            ++kept;
        }
    }
    list->length = kept;
}

int main(void)
{
    ArrayList list;
    if (scanf("%d", &list.length) != 1 || list.length < 0 || list.length > CAPACITY)
    {
        return EXIT_FAILURE;
    }
    for (int i = 0; i < list.length; ++i)
    {
        if (scanf("%d", &list.data[i]) != 1)
        {
            return EXIT_FAILURE;
        }
    }

    print_list(&list);
    deduplicate_list(&list);
    print_list(&list);
    return EXIT_SUCCESS;
}
