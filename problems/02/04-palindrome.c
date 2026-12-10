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

static bool read_line(SeqString *string)
{
    if (fgets(string->data, sizeof string->data, stdin) == NULL)
    {
        return false;
    }
    string->length = (int)strcspn(string->data, "\n");
    return string->length <= MAX_LENGTH;
}

static bool is_palindrome(const SeqString *string)
{
    for (int left = 0, right = string->length - 1; left < right; ++left, --right)
    {
        if (string->data[left] != string->data[right])
        {
            return false;
        }
    }
    return true;
}

int main(void)
{
    SeqString string;
    if (!read_line(&string))
    {
        return EXIT_FAILURE;
    }
    puts(is_palindrome(&string) ? "YES" : "NO");
    return EXIT_SUCCESS;
}
