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
    long long weight = strtoll(token, &end, 10);
    if (*end != '\0' || weight < -1000000000LL || weight > 1000000000LL || *used == length)
    {
        return false;
    }
    Node *node = &storage[(*used)++];
    node->weight = weight;
    *root = node;
    return read_tree(&node->left, storage, length, used) &&
           read_tree(&node->right, storage, length, used);
}

static long long wpl(const Node *root, int depth)
{
    if (root == NULL)
    {
        return 0;
    }
    if (root->left == NULL && root->right == NULL)
    {
        return root->weight * depth;
    }
    return wpl(root->left, depth + 1) + wpl(root->right, depth + 1);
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

    printf("%lld\n", wpl(root, 0));
    free(storage);
    return EXIT_SUCCESS;
}
