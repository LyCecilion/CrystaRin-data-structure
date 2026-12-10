#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    long long value;
    struct Node *next;
} Node;

static bool read_list(Node **first, int length)
{
    Node **slot = first;
    for (int i = 0; i < length; ++i)
    {
        long long value;
        if (scanf("%lld", &value) != 1 || value < 1 || value > 1000000000LL)
        {
            return false;
        }
        Node *node = malloc(sizeof(*node));
        if (node == NULL)
        {
            return false;
        }
        *node = (Node){.value = value, .next = NULL};
        *slot = node;
        slot = &node->next;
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

static long long max_twin_sum(Node *first)
{
    Node *middle = first;
    for (const Node *fast = first->next; fast->next != NULL; fast = fast->next->next)
    {
        middle = middle->next;
    }
    Node *second = middle->next;
    middle->next = NULL;
    second = reverse_list(second);
    long long maximum = 0;
    for (const Node *left = first, *right = second; right != NULL;
         left = left->next, right = right->next)
    {
        long long sum = left->value + right->value;
        if (sum > maximum)
        {
            maximum = sum;
        }
    }
    middle->next = reverse_list(second);
    return maximum;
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
    if (scanf("%d", &length) != 1 || length < 2 || length % 2 != 0)
    {
        return EXIT_FAILURE;
    }

    Node *first = NULL;
    if (!read_list(&first, length))
    {
        free_list(first);
        return EXIT_FAILURE;
    }
    printf("%lld\n", max_twin_sum(first));
    free_list(first);
    return EXIT_SUCCESS;
}
