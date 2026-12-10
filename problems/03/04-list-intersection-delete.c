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

static void delete_intersection(ListNode *sentinel, const ListNode *b, const ListNode *c)
{
    ListNode *prev = sentinel;
    while (prev->next != NULL && b != NULL && c != NULL)
    {
        ListNode *current = prev->next;
        int value = current->value;
        while (b != NULL && b->value < value)
        {
            b = b->next;
        }
        while (c != NULL && c->value < value)
        {
            c = c->next;
        }

        if (b != NULL && b->value == value && c != NULL && c->value == value)
        {
            prev->next = current->next;
            free(current);
        }
        else
        {
            prev = current;
        }
    }
}

int main(void)
{
    ListNode a = {0};
    ListNode b = {0};
    ListNode c = {0};
    bool ok = read_list(&a.next) && read_list(&b.next) && read_list(&c.next);
    if (ok)
    {
        delete_intersection(&a, b.next, c.next);
        print_list(a.next);
    }
    destroy_list(a.next);
    destroy_list(b.next);
    destroy_list(c.next);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
