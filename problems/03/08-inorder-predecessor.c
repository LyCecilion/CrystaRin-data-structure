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

static bool find_predecessor(TreeNode *root, char target, const TreeNode **predecessor)
{
    const TreeNode *previous = NULL;
    bool found = false;
    TreeNode *current = root;
    while (current != NULL)
    {
        if (current->left != NULL)
        {
            TreeNode *thread = current->left;
            while (thread->right != NULL && thread->right != current)
            {
                thread = thread->right;
            }
            if (thread->right == NULL)
            {
                thread->right = current;
                current = current->left;
                continue;
            }
            thread->right = NULL;
        }
        if (!found && current->value == target)
        {
            *predecessor = previous;
            found = true;
        }
        previous = current;
        current = current->right;
    }
    return found;
}

int main(void)
{
    TreeNode *root = NULL;
    char target;
    if (!read_tree(&root) || scanf(" %c", &target) != 1)
    {
        destroy_tree(root);
        return EXIT_FAILURE;
    }

    const TreeNode *predecessor = NULL;
    if (!find_predecessor(root, target, &predecessor))
    {
        puts("NOT FOUND");
    }
    else if (predecessor == NULL)
    {
        puts("NONE");
    }
    else
    {
        printf("%c\n", predecessor->value);
    }
    destroy_tree(root);
    return EXIT_SUCCESS;
}
