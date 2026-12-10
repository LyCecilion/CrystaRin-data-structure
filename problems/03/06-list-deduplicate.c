#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct ListNode
{
    int value;
    struct ListNode *next;
} ListNode;

static bool read_list(ListNode **first)
{
    int length;
    if (scanf("%d", &length) != 1 || length < 0)
    {
        return false;
    }
    for (int i = 0; i < length; ++i)
    {
        int value;
        if (scanf("%d", &value) != 1)
        {
            return false;
        }
        ListNode *node = malloc(sizeof *node);
        if (node == NULL)
        {
            return false;
        }
        *node = (ListNode){.value = value};
        *first = node;
        first = &node->next;
    }
    return true;
}

static void print_list(const ListNode *first)
{
    for (const ListNode *node = first; node != NULL; node = node->next)
    {
        printf("%d->", node->value);
    }
    puts("NULL");
}

static void destroy_list(ListNode *first)
{
    while (first != NULL)
    {
        ListNode *next = first->next;
        free(first);
        first = next;
    }
}

typedef struct SeenNode
{
    struct SeenNode *child[2];
    bool present;
} SeenNode;

typedef struct SeenBlock
{
    struct SeenBlock *next;
    SeenNode nodes[];
} SeenBlock;

static bool mark_seen(SeenNode *node, SeenBlock **blocks, unsigned int key, bool *repeated)
{
    while (key != 0)
    {
        unsigned int bit = key & 1U;
        if (node->child[bit] == NULL)
        {
            // Once a branch is missing, the entire remaining path is new.
            int length = 0;
            for (unsigned int remaining = key; remaining != 0; remaining >>= 1)
            {
                ++length;
            }
            SeenBlock *block = malloc(sizeof(*block) + (size_t)length * sizeof(*block->nodes));
            if (block == NULL)
            {
                return false;
            }
            block->next = *blocks;
            *blocks = block;
            for (int i = 0; i < length; ++i)
            {
                SeenNode *child = &block->nodes[i];
                *child = (SeenNode){0};
                node->child[key & 1U] = child;
                node = child;
                key >>= 1;
            }
            break;
        }
        node = node->child[bit];
        key >>= 1;
    }
    *repeated = node->present;
    node->present = true;
    return true;
}

static void destroy_seen(SeenBlock *block)
{
    while (block != NULL)
    {
        SeenBlock *next = block->next;
        free(block);
        block = next;
    }
}

static bool remove_duplicates(ListNode **link)
{
    SeenNode seen = {0};
    SeenBlock *blocks = NULL;
    while (*link != NULL)
    {
        ListNode *current = *link;
        bool repeated;
        if (!mark_seen(&seen, &blocks, (unsigned int)current->value, &repeated))
        {
            destroy_seen(blocks);
            return false;
        }
        if (repeated)
        {
            *link = current->next;
            free(current);
        }
        else
        {
            link = &current->next;
        }
    }
    destroy_seen(blocks);
    return true;
}

int main(void)
{
    ListNode *first = NULL;
    bool ok = read_list(&first) && remove_duplicates(&first);
    if (ok)
    {
        print_list(first);
    }
    destroy_list(first);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
