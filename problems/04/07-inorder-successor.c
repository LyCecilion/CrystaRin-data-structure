#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define LABEL_CAPACITY 32

typedef struct Node
{
    char label[LABEL_CAPACITY];
    struct Node *left;
    struct Node *right;
} Node;

static bool read_tree(Node **root, Node *storage, int length, int *used)
{
    char token[LABEL_CAPACITY];
    if (scanf("%31s", token) != 1)
    {
        return false;
    }
    if (strcmp(token, "#") == 0)
    {
        *root = NULL;
        return true;
    }
    if (*used == length || strcmp(token, "NONE") == 0)
    {
        return false;
    }
    Node *node = &storage[(*used)++];
    strcpy(node->label, token);
    *root = node;
    return read_tree(&node->left, storage, length, used) &&
           read_tree(&node->right, storage, length, used);
}

static const Node *inorder_successor(Node *root, const char *target)
{
    bool seen_target = false;
    const Node *successor = NULL;
    Node *node = root;
    while (node != NULL)
    {
        if (node->left != NULL)
        {
            Node *predecessor = node->left;
            while (predecessor->right != NULL && predecessor->right != node)
            {
                predecessor = predecessor->right;
            }
            if (predecessor->right == NULL)
            {
                predecessor->right = node;
                node = node->left;
                continue;
            }
            predecessor->right = NULL;
        }

        if (seen_target)
        {
            if (successor == NULL)
            {
                successor = node;
            }
        }
        else if (strcmp(node->label, target) == 0)
        {
            seen_target = true;
        }
        // Continue after a match to remove every temporary thread.
        node = node->right;
    }
    return successor;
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
    char target[LABEL_CAPACITY];
    if (!read_tree(&root, storage, length, &used) || used != length || scanf("%31s", target) != 1)
    {
        free(storage);
        return EXIT_FAILURE;
    }

    const Node *successor = inorder_successor(root, target);
    puts(successor == NULL ? "NONE" : successor->label);
    free(storage);
    return EXIT_SUCCESS;
}
