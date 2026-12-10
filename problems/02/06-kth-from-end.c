#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    char data;
    struct Node *next;
} Node;

static const Node *kth_from_end(const Node *first, int k)
{
    const Node *lead = first;
    for (int i = 0; i < k; ++i)
    {
        if (lead == NULL)
        {
            return NULL;
        }
        lead = lead->next;
    }
    const Node *follow = first;
    while (lead != NULL)
    {
        lead = lead->next;
        follow = follow->next;
    }
    return follow;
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
    Node sentinel = {0};
    Node *tail = &sentinel;
    int ch;
    while ((ch = getchar()) != EOF && ch != '\n')
    {
        Node *node = malloc(sizeof *node);
        if (node == NULL)
        {
            free_list(sentinel.next);
            return EXIT_FAILURE;
        }
        *node = (Node){.data = (char)ch};
        tail->next = node;
        tail = node;
    }
    int k;
    if (scanf("%d", &k) != 1 || k <= 0)
    {
        free_list(sentinel.next);
        return EXIT_FAILURE;
    }

    const Node *result = kth_from_end(sentinel.next, k);
    if (result == NULL)
    {
        puts("NONE");
    }
    else
    {
        printf("[%c]\n", result->data);
    }
    free_list(sentinel.next);
    return EXIT_SUCCESS;
}
