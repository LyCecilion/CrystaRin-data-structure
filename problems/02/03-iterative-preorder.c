#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    char data;
    struct Node *left;
    struct Node *right;
} Node;

static void free_tree(Node *root)
{
    if (root != NULL)
    {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}

static bool read_tree(Node **root)
{
    char data;
    if (scanf(" %c", &data) != 1)
    {
        return false;
    }
    if (data == '#')
    {
        *root = NULL;
        return true;
    }
    Node *node = malloc(sizeof *node);
    if (node == NULL)
    {
        return false;
    }
    *node = (Node){.data = data};
    if (!read_tree(&node->left) || !read_tree(&node->right))
    {
        free_tree(node);
        return false;
    }
    *root = node;
    return true;
}

static void print_node(const Node *node, bool *first)
{
    if (!*first)
    {
        putchar(' ');
    }
    putchar(node->data);
    *first = false;
}

static bool print_preorder(const Node *root)
{
    const Node **stack = NULL;
    int length = 0;
    int capacity = 0;
    bool first = true;
    const Node *node = root;
    while (node != NULL)
    {
        print_node(node, &first);
        if (node->left != NULL)
        {
            if (node->right != NULL)
            {
                if (length == capacity)
                {
                    int new_capacity = capacity == 0 ? 1 : capacity * 2;
                    const Node **grown = realloc(stack, (size_t)new_capacity * sizeof *stack);
                    if (grown == NULL)
                    {
                        free(stack);
                        return false;
                    }
                    stack = grown;
                    capacity = new_capacity;
                }
                stack[length++] = node->right;
            }
            node = node->left;
        }
        else if (node->right != NULL)
        {
            node = node->right;
        }
        else
        {
            node = length == 0 ? NULL : stack[--length];
        }
    }
    putchar('\n');
    free(stack);
    return true;
}

static void print_inorder(const Node *root, bool *first)
{
    if (root != NULL)
    {
        print_inorder(root->left, first);
        print_node(root, first);
        print_inorder(root->right, first);
    }
}

int main(void)
{
    Node *root;
    if (!read_tree(&root))
    {
        return EXIT_FAILURE;
    }
    if (root == NULL)
    {
        puts("#\n#");
        return EXIT_SUCCESS;
    }
    if (!print_preorder(root))
    {
        free_tree(root);
        return EXIT_FAILURE;
    }
    bool first = true;
    print_inorder(root, &first);
    putchar('\n');
    free_tree(root);
    return EXIT_SUCCESS;
}
