#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode
{
    char value;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

static bool read_tree(TreeNode **root)
{
    char value;
    if (scanf(" %c", &value) != 1)
    {
        return false;
    }
    if (value == '#')
    {
        return true;
    }

    TreeNode *node = malloc(sizeof *node);
    if (node == NULL)
    {
        return false;
    }
    *node = (TreeNode){.value = value};
    *root = node;
    return read_tree(&node->left) && read_tree(&node->right);
}

static void destroy_tree(TreeNode *root)
{
    if (root != NULL)
    {
        destroy_tree(root->left);
        destroy_tree(root->right);
        free(root);
    }
}

static void print_value(char value, bool *first)
{
    if (!*first)
    {
        putchar(' ');
    }
    putchar(value);
    *first = false;
}

static void print_preorder(const TreeNode *root, bool *first)
{
    if (root != NULL)
    {
        print_value(root->value, first);
        print_preorder(root->left, first);
        print_preorder(root->right, first);
    }
}

static void print_inorder(const TreeNode *root, bool *first)
{
    if (root != NULL)
    {
        print_inorder(root->left, first);
        print_value(root->value, first);
        print_inorder(root->right, first);
    }
}

static void mirror_tree(TreeNode *root)
{
    if (root != NULL)
    {
        TreeNode *left = root->left;
        root->left = root->right;
        root->right = left;
        mirror_tree(root->left);
        mirror_tree(root->right);
    }
}

static void print_orders(const TreeNode *root)
{
    bool first = true;
    print_preorder(root, &first);
    putchar('\n');
    first = true;
    print_inorder(root, &first);
    putchar('\n');
}

int main(void)
{
    TreeNode *root = NULL;
    if (!read_tree(&root))
    {
        destroy_tree(root);
        return EXIT_FAILURE;
    }
    if (root == NULL)
    {
        puts("EMPTY");
        return EXIT_SUCCESS;
    }

    print_orders(root);
    mirror_tree(root);
    print_orders(root);
    destroy_tree(root);
    return EXIT_SUCCESS;
}
