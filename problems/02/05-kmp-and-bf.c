#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum
{
    MAX_LENGTH = 255
};

typedef struct
{
    char data[MAX_LENGTH + 2];
    int length;
} SeqString;

typedef struct
{
    int index;
    int comparisons;
} Match;

static bool read_line(SeqString *string)
{
    if (fgets(string->data, sizeof string->data, stdin) == NULL)
    {
        return false;
    }
    string->length = (int)strcspn(string->data, "\n");
    return string->length <= MAX_LENGTH;
}

static void build_next(const SeqString *pattern, int next[])
{
    int prefix = -1;
    next[0] = -1;
    for (int j = 0; j + 1 < pattern->length; ++j)
    {
        while (prefix >= 0 && pattern->data[j] != pattern->data[prefix])
        {
            prefix = next[prefix];
        }
        next[j + 1] = ++prefix;
    }
}

static Match search_kmp(const SeqString *text, const SeqString *pattern, const int next[])
{
    Match result = {.index = -1};
    int i = 0;
    int j = 0;
    while (i < text->length && j < pattern->length)
    {
        if (j < 0)
        {
            ++i;
            j = 0;
        }
        else
        {
            ++result.comparisons;
            if (text->data[i] == pattern->data[j])
            {
                ++i;
                ++j;
            }
            else
            {
                j = next[j];
            }
        }
    }
    if (j == pattern->length)
    {
        result.index = i - j;
    }
    return result;
}

static Match search_bf(const SeqString *text, const SeqString *pattern)
{
    Match result = {.index = -1};
    for (int start = 0; start < text->length; ++start)
    {
        int j = 0;
        while (j < pattern->length && start + j < text->length)
        {
            ++result.comparisons;
            if (text->data[start + j] != pattern->data[j])
            {
                break;
            }
            ++j;
        }
        if (j == pattern->length)
        {
            result.index = start;
            break;
        }
    }
    return result;
}

int main(void)
{
    SeqString text;
    SeqString pattern;
    if (!read_line(&text) || !read_line(&pattern) || pattern.length == 0)
    {
        return EXIT_FAILURE;
    }

    int next[MAX_LENGTH];
    build_next(&pattern, next);
    Match kmp = search_kmp(&text, &pattern, next);
    Match bf = search_bf(&text, &pattern);
    printf("KMP %d %d\n", kmp.index, kmp.comparisons);
    printf("BF %d %d\n", bf.index, bf.comparisons);
    fputs("next", stdout);
    for (int i = 0; i < pattern.length; ++i)
    {
        printf(" %d", next[i]);
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
