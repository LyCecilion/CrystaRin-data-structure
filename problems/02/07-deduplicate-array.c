#include <stdio.h>
#include <stdlib.h>

enum
{
    CAPACITY = 1024,
    RADIX_BITS = 8,
    RADIX = 1 << RADIX_BITS
};

typedef struct
{
    int data[CAPACITY];
    int length;
} SeqList;

static unsigned int digit(int value, int shift)
{
    return ((unsigned int)value >> shift) & (RADIX - 1u);
}

static void purge(SeqList *list)
{
    int indexes[CAPACITY];
    int scratch[CAPACITY];
    int *order = indexes;
    int *sorted = scratch;
    unsigned int maximum = 0;
    for (int i = 0; i < list->length; ++i)
    {
        order[i] = i;
        unsigned int value = (unsigned int)list->data[i];
        if (value > maximum)
        {
            maximum = value;
        }
    }

    for (int shift = 0; maximum != 0; shift += RADIX_BITS, maximum >>= RADIX_BITS)
    {
        int positions[RADIX] = {0};
        for (int i = 0; i < list->length; ++i)
        {
            ++positions[digit(list->data[order[i]], shift)];
        }
        int start = 0;
        for (int i = 0; i < RADIX; ++i)
        {
            int count = positions[i];
            positions[i] = start;
            start += count;
        }
        for (int i = 0; i < list->length; ++i)
        {
            int index = order[i];
            sorted[positions[digit(list->data[index], shift)]++] = index;
        }
        int *previous = order;
        order = sorted;
        sorted = previous;
    }

    int previous_value = 0;
    for (int i = 0; i < list->length; ++i)
    {
        int index = order[i];
        int value = list->data[index];
        if (value == previous_value)
        {
            list->data[index] = 0;
        }
        previous_value = value;
    }

    int length = 0;
    for (int i = 0; i < list->length; ++i)
    {
        if (list->data[i] != 0)
        {
            list->data[length++] = list->data[i];
        }
    }
    list->length = length;
}

int main(void)
{
    SeqList list;
    list.length = 0;
    int value;
    int status;
    while ((status = scanf("%d", &value)) == 1)
    {
        if (list.length == CAPACITY || value <= 0)
        {
            return EXIT_FAILURE;
        }
        list.data[list.length++] = value;
    }
    if (status != EOF || list.length == 0)
    {
        return EXIT_FAILURE;
    }
    purge(&list);
    for (int i = 0; i < list.length; ++i)
    {
        printf("%s%d", i == 0 ? "" : " ", list.data[i]);
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
