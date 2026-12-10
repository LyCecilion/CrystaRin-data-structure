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

static const Node *find_middle(const Node *first)
{
    const Node *slow = first;
    const Node *fast = first;
    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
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

    const Node *middle = find_middle(sentinel.next);
    if (middle == NULL)
    {
        puts("EMPTY");
    }
    else
    {
        printf("%d\n", middle->value);
    }
    destroy_list(sentinel.next);
    return EXIT_SUCCESS;
}
