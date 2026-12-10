#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000

typedef struct Node
{
    long long key;
    struct Node *left;
    struct Node *right;
} Node;

static bool read_tree(Node **root, Node *storage, int length, int *used)
{
    char token[32];
    if (scanf("%31s", token) != 1)
    {
        return false;
    }
    if (strcmp(token, "#") == 0)
    {
        *root = NULL;
        return true;
    }

    char *end;
    long long key = strtoll(token, &end, 10);
    if (*end != '\0' || key < -1000000000LL || key > 1000000000LL || *used == length)
    {
        return false;
    }
    Node *node = &storage[(*used)++];
    node->key = key;
    *root = node;
    return read_tree(&node->left, storage, length, used) &&
           read_tree(&node->right, storage, length, used);
}

static void extrema(const Node *root, long long *minimum, long long *maximum)
{
    const Node *leftmost = root;
    while (leftmost->left != NULL)
    {
        leftmost = leftmost->left;
    }
    const Node *rightmost = root;
    while (rightmost->right != NULL)
    {
        rightmost = rightmost->right;
    }
    *minimum = leftmost->key;
    *maximum = rightmost->key;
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
    int used = 0;
    if (!read_tree(&root, storage, length, &used) || used != length)
    {
        free(storage);
        return EXIT_FAILURE;
    }

    if (root == NULL)
    {
        puts("EMPTY");
    }
    else
    {
        long long minimum;
        long long maximum;
        extrema(root, &minimum, &maximum);
        printf("%lld %lld\n", minimum, maximum);
    }
    free(storage);
    return EXIT_SUCCESS;
}
