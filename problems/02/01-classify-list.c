#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    char data;
    struct Node *next;
} Node;

enum Category
{
    LETTER,
    DIGIT,
    OTHER,
    CATEGORY_COUNT
};

static enum Category category(char data)
{
    if ((data >= 'A' && data <= 'Z') || (data >= 'a' && data <= 'z'))
    {
        return LETTER;
    }
    if (data >= '0' && data <= '9')
    {
        return DIGIT;
    }
    return OTHER;
}

static void split_list(Node *source, Node groups[CATEGORY_COUNT])
{
    Node *tails[CATEGORY_COUNT];
    for (int i = 0; i < CATEGORY_COUNT; ++i)
    {
        groups[i].next = &groups[i];
        tails[i] = &groups[i];
    }

    Node *node = source->next;
    source->next = NULL;
    while (node != NULL)
    {
        Node *next = node->next;
        enum Category kind = category(node->data);
        node->next = &groups[kind];
        tails[kind]->next = node;
        tails[kind] = node;
        node = next;
    }
}

static void clear_list(Node *node, const Node *end)
{
    while (node != end)
    {
        Node *next = node->next;
        free(node);
        node = next;
    }
}

int main(void)
{
    Node source = {0};
    Node *tail = &source;
    int ch;
    while ((ch = getchar()) != EOF && ch != '\n')
    {
        Node *node = malloc(sizeof *node);
        if (node == NULL)
        {
            clear_list(source.next, NULL);
            return EXIT_FAILURE;
        }
        *node = (Node){.data = (char)ch};
        tail->next = node;
        tail = node;
    }

    Node groups[CATEGORY_COUNT] = {0};
    const char *const labels[CATEGORY_COUNT] = {"letters:", "digits:", "other:"};
    split_list(&source, groups);
    for (int i = 0; i < CATEGORY_COUNT; ++i)
    {
        fputs(labels[i], stdout);
        const Node *end = &groups[i];
        for (const Node *node = end->next; node != end; node = node->next)
        {
            putchar(node->data);
        }
        putchar('\n');
        clear_list(groups[i].next, end);
    }
    return EXIT_SUCCESS;
}
