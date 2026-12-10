#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *next;
} Node;

static void delete_between(Node *sentinel, int minimum, int maximum)
{
    if (minimum == maximum)
    {
        return;
    }
    Node *previous = sentinel;
    while (previous->next != NULL && previous->next->data <= minimum)
    {
        previous = previous->next;
    }
    Node *node = previous->next;
    while (node != NULL && node->data < maximum)
    {
        Node *next = node->next;
        free(node);
        node = next;
    }
    previous->next = node;
}

static void free_list(Node *first)
{
    while (first != NULL)
    {
        Node *next = first->next;
        free(first);
        first = next;
    }
}

int main(void)
{
    int length;
    if (scanf("%d", &length) != 1 || length < 0)
    {
        return EXIT_FAILURE;
    }
    Node sentinel = {0};
    Node *tail = &sentinel;
    for (int i = 0; i < length; ++i)
    {
        int data;
        if (scanf("%d", &data) != 1)
        {
            free_list(sentinel.next);
            return EXIT_FAILURE;
        }
        Node *node = malloc(sizeof *node);
        if (node == NULL)
        {
            free_list(sentinel.next);
            return EXIT_FAILURE;
        }
        *node = (Node){.data = data};
        tail->next = node;
        tail = node;
    }
    int minimum;
    int maximum;
    if (scanf("%d%d", &minimum, &maximum) != 2)
    {
        free_list(sentinel.next);
        return EXIT_FAILURE;
    }
    if (minimum > maximum)
    {
        int lower = maximum;
        maximum = minimum;
        minimum = lower;
    }
    delete_between(&sentinel, minimum, maximum);

    if (sentinel.next == NULL)
    {
        puts("EMPTY");
    }
    else
    {
        for (const Node *node = sentinel.next; node != NULL; node = node->next)
        {
            printf("%d%s", node->data, node->next == NULL ? "\n" : " ");
        }
    }
    free_list(sentinel.next);
    return EXIT_SUCCESS;
}
