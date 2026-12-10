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

static Node *reverse_list(Node *first)
{
    Node *reversed = NULL;
    while (first != NULL)
    {
        Node *next = first->next;
        first->next = reversed;
        reversed = first;
        first = next;
    }
    return reversed;
}

static void reorder_list(Node *sentinel)
{
    Node *first = sentinel->next;
    if (first == NULL)
    {
        return;
    }

    Node *middle = first;
    for (Node *fast = first; fast->next != NULL && fast->next->next != NULL;
         fast = fast->next->next)
    {
        middle = middle->next;
    }
    Node *second = middle->next;
    middle->next = NULL;
    second = reverse_list(second);

    while (second != NULL)
    {
        Node *next_first = first->next;
        Node *next_second = second->next;
        first->next = second;
        second->next = next_first;
        first = next_first;
        second = next_second;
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
    if (scanf("%d", &length) != 1 || length < 0)
    {
        return EXIT_FAILURE;
    }

    Node sentinel = {0};
    if (!read_list(&sentinel, length))
    {
        free_list(sentinel.next);
        return EXIT_FAILURE;
    }
    reorder_list(&sentinel);
    print_list(sentinel.next);
    free_list(sentinel.next);
    return EXIT_SUCCESS;
}
