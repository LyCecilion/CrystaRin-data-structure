#include <stdio.h>
#include <stdlib.h>

enum
{
    CAPACITY = 1023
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

static void reverse_list(ArrayList *list)
{
    for (int left = 0, right = list->length - 1; left < right; ++left, --right)
    {
        int saved = list->data[left];
        list->data[left] = list->data[right];
        list->data[right] = saved;
    }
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
    reverse_list(&list);
    print_list(&list);
    return EXIT_SUCCESS;
}
