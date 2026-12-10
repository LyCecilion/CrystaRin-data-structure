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
        Node *node = malloc(sizeof *node);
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

static void print_list(const Node *sentinel)
{
    printf("head->#");
    for (const Node *node = sentinel->next; node != NULL; node = node->next)
    {
        printf("->%d", node->value);
    }
    puts("->NULL");
}

static void reverse_list(Node *sentinel)
{
    Node *reversed = NULL;
    Node *current = sentinel->next;
    while (current != NULL)
    {
        Node *next = current->next;
        current->next = reversed;
        reversed = current;
        current = next;
    }
    sentinel->next = reversed;
}

static void destroy_list(Node *node)
{
    while (node != NULL)
    {
        Node *next = node->next;
        free(node);
        node = next;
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
        destroy_list(sentinel.next);
        return EXIT_FAILURE;
    }

    print_list(&sentinel);
    reverse_list(&sentinel);
    print_list(&sentinel);
    destroy_list(sentinel.next);
    return EXIT_SUCCESS;
}
