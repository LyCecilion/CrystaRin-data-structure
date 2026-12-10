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
    if (!read_tree(&node->left) || !read_tree(&node->right))
    {
        return false;
    }
    return (node->left == NULL) == (node->right == NULL);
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

static void print_infix(const TreeNode *root, bool is_root)
{
    if (root == NULL)
    {
        return;
    }
    if (root->left == NULL)
    {
        putchar(root->value);
        return;
    }

    if (!is_root)
    {
        putchar('(');
    }
    print_infix(root->left, false);
    putchar(root->value);
    print_infix(root->right, false);
    if (!is_root)
    {
        putchar(')');
    }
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

    print_infix(root, true);
    putchar('\n');
    destroy_tree(root);
    return EXIT_SUCCESS;
}
