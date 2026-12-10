#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct ChildSiblingNode
{
    char value;
    struct ChildSiblingNode *first_child;
    struct ChildSiblingNode *next_sibling;
} ChildSiblingNode;

static bool read_tree(ChildSiblingNode **root)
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

    ChildSiblingNode *node = malloc(sizeof *node);
    if (node == NULL)
    {
        return false;
    }
    *node = (ChildSiblingNode){.value = value};
    *root = node;
    return read_tree(&node->first_child) && read_tree(&node->next_sibling);
}

static void destroy_tree(ChildSiblingNode *root)
{
    if (root != NULL)
    {
        destroy_tree(root->first_child);
        destroy_tree(root->next_sibling);
        free(root);
    }
}

static int tree_depth(const ChildSiblingNode *root)
{
    if (root == NULL)
    {
        return 0;
    }

    int deepest_child = 0;
    for (const ChildSiblingNode *child = root->first_child; child != NULL;
         child = child->next_sibling)
    {
        int depth = tree_depth(child);
        if (depth > deepest_child)
        {
            deepest_child = depth;
        }
    }
    return deepest_child + 1;
}

int main(void)
{
    ChildSiblingNode *root = NULL;
    if (!read_tree(&root) || (root != NULL && root->next_sibling != NULL))
    {
        destroy_tree(root);
        return EXIT_FAILURE;
    }

    printf("%d\n", tree_depth(root));
    destroy_tree(root);
    return EXIT_SUCCESS;
}
