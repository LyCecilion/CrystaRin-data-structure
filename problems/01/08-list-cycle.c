#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    char value;
    struct Node *next;
} Node;

static Node *read_list(Node *sentinel, int length, int entry_index)
{
    Node *tail = sentinel;
    Node *target = NULL;
    for (int i = 0; i < length; ++i)
    {
        char value;
        if (scanf(" %c", &value) != 1)
        {
            return NULL;
        }
        Node *node = malloc(sizeof *node);
        if (node == NULL)
        {
            return NULL;
        }
        *node = (Node){.value = value, .next = NULL};
        tail->next = node;
        tail = node;
        if (i == entry_index)
        {
            target = node;
        }
    }
    tail->next = target;
    return tail;
}

static const Node *find_cycle_entry(const Node *first, int *entry_index)
{
    const Node *slow = first;
    const Node *fast = first;
    do
    {
        if (fast == NULL || fast->next == NULL)
        {
            return NULL;
        }
        slow = slow->next;
        fast = fast->next->next;
    } while (slow != fast);

    slow = first;
    *entry_index = 0;
    while (slow != fast)
    {
        slow = slow->next;
        fast = fast->next;
        ++*entry_index;
    }
    return slow;
}

static void print_list(const Node *first, const Node *entry)
{
    const Node *node = first;
    while (node != entry)
    {
        printf("%c->", node->value);
        node = node->next;
    }
    if (entry == NULL)
    {
        puts("NULL");
        return;
    }

    printf("(%c", entry->value);
    for (node = entry->next; node != entry; node = node->next)
    {
        printf("->%c", node->value);
    }
    puts(")->...");
}

static void destroy_list(Node *node)
{
    while (node != NULL)
    {
        Node *next = node->next;
        free(node);
        node = next;
    }
}

int main(void)
{
    int length;
    int link_index;
    if (scanf("%d%d", &length, &link_index) != 2 || length < 3 || link_index < -1 ||
        link_index >= length)
    {
        return EXIT_FAILURE;
    }

    Node sentinel = {0};
    Node *tail = read_list(&sentinel, length, link_index);
    if (tail == NULL)
    {
        destroy_list(sentinel.next);
        return EXIT_FAILURE;
    }

    int detected_index;
    const Node *entry = find_cycle_entry(sentinel.next, &detected_index);
    if (entry == NULL)
    {
        puts("NO");
    }
    else
    {
        printf("YES %d\n", detected_index);
    }
    print_list(sentinel.next, entry);
    tail->next = NULL;
    destroy_list(sentinel.next);
    return EXIT_SUCCESS;
}
