#include <stdbool.h>
#include <stdint.h>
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

typedef struct
{
    const TreeNode **data;
    size_t length;
    size_t capacity;
} NodeStack;

static bool push(NodeStack *stack, const TreeNode *node)
{
    if (stack->length == stack->capacity)
    {
        size_t limit = SIZE_MAX / sizeof *stack->data;
        size_t capacity = stack->capacity == 0 ? 1 : stack->capacity;
        if (capacity <= limit / 2)
        {
            capacity *= 2;
        }
        else
        {
            capacity = limit;
        }
        if (capacity == stack->capacity)
        {
            return false;
        }
        const TreeNode **data = realloc(stack->data, capacity * sizeof *data);
        if (data == NULL)
        {
            return false;
        }
        stack->data = data;
        stack->capacity = capacity;
    }
    stack->data[stack->length++] = node;
    return true;
}

static bool print_postorder(const TreeNode *root)
{
    NodeStack stack = {0};
    const TreeNode *current = root;
    const TreeNode *last = NULL;
    bool first = true;
    while (current != NULL || stack.length != 0)
    {
        if (current != NULL)
        {
            if (!push(&stack, current))
            {
                free(stack.data);
                return false;
            }
            current = current->left;
        }
        else
        {
            const TreeNode *top = stack.data[stack.length - 1];
            if (top->right != NULL && top->right != last)
            {
                current = top->right;
            }
            else
            {
                --stack.length;
                print_value(top->value, &first);
                last = top;
            }
        }
    }
    free(stack.data);
    putchar('\n');
    return true;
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

    bool ok = print_postorder(root);
    if (ok)
    {
        bool first = true;
        print_inorder(root, &first);
        putchar('\n');
    }
    destroy_tree(root);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
