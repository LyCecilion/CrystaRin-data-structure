#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000

typedef struct Node
{
    long long weight;
    struct Node *left;
    struct Node *right;
} Node;

static bool read_tree(Node **root, Node *storage, int length)
{
    Node ***pending = malloc((size_t)(length + 1) * sizeof(*pending));
    if (pending == NULL)
    {
        return false;
    }
    int used = 0;
    int count = 0;
    pending[count++] = root;
    while (count != 0)
    {
        Node **slot = pending[--count];
        char token[32];
        if (scanf("%31s", token) != 1)
        {
            free(pending);
            return false;
        }
        if (strcmp(token, "#") == 0)
        {
            *slot = NULL;
            continue;
        }

        char *end;
        long long weight = strtoll(token, &end, 10);
        if (*end != '\0' || weight < -1000000000LL || weight > 1000000000LL || used == length)
        {
            free(pending);
            return false;
        }
        Node *node = &storage[used++];
        node->weight = weight;
        *slot = node;
        pending[count++] = &node->right;
        pending[count++] = &node->left;
    }
    free(pending);
    return used == length;
}

static long long wpl(const Node *root, const Node **queue)
{
    long long sum = 0;
    int first = 0;
    int end = 0;
    queue[end++] = root;
    for (int depth = 0; first < end; ++depth)
    {
        int level_end = end;
        while (first < level_end)
        {
            const Node *node = queue[first++];
            if (node->left == NULL && node->right == NULL)
            {
                sum += node->weight * depth;
            }
            if (node->left != NULL)
            {
                queue[end++] = node->left;
            }
            if (node->right != NULL)
            {
                queue[end++] = node->right;
            }
        }
    }
    return sum;
}

int main(void)
{
    int length;
    if (scanf("%d", &length) != 1 || length < 0 || length > MAX_NODES)
    {
        return EXIT_FAILURE;
    }

    Node *storage = length == 0 ? NULL : malloc((size_t)length * sizeof(*storage));
    if (length != 0 && storage == NULL)
    {
        return EXIT_FAILURE;
    }
    Node *root;
    if (!read_tree(&root, storage, length))
    {
        free(storage);
        return EXIT_FAILURE;
    }

    long long sum = 0;
    if (length != 0)
    {
        const Node **queue = malloc((size_t)length * sizeof(*queue));
        if (queue == NULL)
        {
            free(storage);
            return EXIT_FAILURE;
        }
        sum = wpl(root, queue);
        free(queue);
    }
    printf("%lld\n", sum);
    free(storage);
    return EXIT_SUCCESS;
}
