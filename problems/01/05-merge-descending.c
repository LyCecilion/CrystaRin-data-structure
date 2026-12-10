#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int value;
    struct Node *next;
} Node;

static bool read_list(Node *sentinel)
{
    int length;
    if (scanf("%d", &length) != 1 || length < 0)
    {
        return false;
    }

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

static void merge_descending(Node *first, Node *second, Node *result)
{
    while (first->next != NULL || second->next != NULL)
    {
        Node *source = first;
        if (first->next == NULL ||
            (second->next != NULL && second->next->value < first->next->value))
        {
            source = second;
        }
        Node *node = source->next;
        source->next = node->next;
        node->next = result->next;
        result->next = node;
    }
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
    Node first = {0};
    Node second = {0};
    if (!read_list(&first) || !read_list(&second))
    {
        destroy_list(first.next);
        destroy_list(second.next);
        return EXIT_FAILURE;
    }

    Node result = {0};
    merge_descending(&first, &second, &result);
    print_list(&result);
    destroy_list(result.next);
    return EXIT_SUCCESS;
}
