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

static void mirror(Node *root)
{
    if (root == NULL)
    {
        return;
    }
    Node *left = root->left;
    root->left = root->right;
    root->right = left;
    mirror(root->left);
    mirror(root->right);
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

static void print_preorder(const Node *root, bool *first)
{
    if (root != NULL)
    {
        print_node(root, first);
        print_preorder(root->left, first);
        print_preorder(root->right, first);
    }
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

static void print_traversals(const Node *root)
{
    if (root == NULL)
    {
        puts("#\n#");
        return;
    }
    bool first = true;
    print_preorder(root, &first);
    putchar('\n');
    first = true;
    print_inorder(root, &first);
    putchar('\n');
}

int main(void)
{
    Node *root;
    if (!read_tree(&root))
    {
        return EXIT_FAILURE;
    }
    print_traversals(root);
    mirror(root);
    print_traversals(root);
    free_tree(root);
    return EXIT_SUCCESS;
}
