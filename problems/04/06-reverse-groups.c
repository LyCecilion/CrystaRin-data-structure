#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int value;
    struct Node *next;
} Node;

static bool read_list(Node *sentinel, int length)
{
    Node *tail = sentinel;
    for (int i = 0; i < length; ++i)
    {
        int value;
        if (scanf("%d", &value) != 1)
        {
            return false;
        }
        Node *node = malloc(sizeof(*node));
        if (node == NULL)
        {
            return false;
        }
        *node = (Node){.value = value, .next = NULL};
        tail->next = node;
        tail = node;
    }
    return true;
}

static void reverse_groups(Node *sentinel, int group_size)
{
    if (group_size == 1)
    {
        return;
    }
    Node *before = sentinel;
    for (;;)
    {
        Node *last = before;
        for (int i = 0; i < group_size; ++i)
        {
            last = last->next;
            if (last == NULL)
            {
                return;
            }
        }

        Node *after = last->next;
        Node *first = before->next;
        Node *previous = after;
        for (Node *current = first; current != after;)
        {
            Node *next = current->next;
            current->next = previous;
            previous = current;
            current = next;
        }
        before->next = last;
        before = first;
    }
}

static void print_list(const Node *first)
{
    if (first == NULL)
    {
        puts("EMPTY");
        return;
    }
    for (const Node *node = first; node != NULL; node = node->next)
    {
        printf("%s%d", node == first ? "" : " ", node->value);
    }
    putchar('\n');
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
    int group_size;
    if (scanf("%d%d", &length, &group_size) != 2 || length < 0 || group_size < 1)
    {
        return EXIT_FAILURE;
    }

    Node sentinel = {0};
    if (!read_list(&sentinel, length))
    {
        free_list(sentinel.next);
        return EXIT_FAILURE;
    }
    reverse_groups(&sentinel, group_size);
    print_list(sentinel.next);
    free_list(sentinel.next);
    return EXIT_SUCCESS;
}
