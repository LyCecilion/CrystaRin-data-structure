#include <assert.h>
#include <limits.h>

static void assert_string(const SeqString *actual, const char *expected)
{
    assert(actual->length == (int)strlen(expected));
    assert(strcmp(actual->data, expected) == 0);
}

static void test_editing(void)
{
    SeqString out = {0};
    SeqString left = {"sun", 3};
    SeqString right = {"rise", 4};
    const SeqString empty = {0};
    assert(string_concat(&out, &left, &right));
    assert_string(&out, "sunrise");
    assert(string_concat(&right, &left, &right));
    assert_string(&right, "sunrise");
    assert(string_concat(&left, &left, &left));
    assert_string(&left, "sunsun");
    assert(string_concat(&left, &empty, &left));
    assert_string(&left, "sunsun");

    assert(string_slice(&out, &out, 3, 4));
    assert_string(&out, "rise");
    assert(!string_slice(&out, &out, 2, INT_MAX));
    assert_string(&out, "rise");
    assert(string_slice(&out, &out, 4, 0));
    assert_string(&out, "");
    assert(!string_slice(&out, &right, right.length, 1));
    assert_string(&out, "");

    SeqString target = {"abcd", 4};
    const SeqString added = {"XY", 2};
    const SeqString z = {"ZZZ", 3};
    const SeqString bc = {"bc", 2};
    assert(string_insert(&target, 2, &added));
    assert_string(&target, "abXYcd");
    assert(string_erase(&target, 2, 2));
    assert_string(&target, "abcd");
    assert(string_replace_first(&target, 1, &bc, &z));
    assert_string(&target, "aZZZd");
    assert(!string_replace_first(&target, 0, &bc, &z));
    assert_string(&target, "aZZZd");
    assert(!string_erase(&target, 1, -1));
    assert_string(&target, "aZZZd");
    assert(string_erase(&target, 4, INT_MAX));
    assert_string(&target, "aZZZ");
    assert(string_replace_first(&target, 4, &empty, &added));
    assert_string(&target, "aZZZXY");
    assert(string_replace_first(&target, 1, &z, &empty));
    assert_string(&target, "aXY");
    assert(string_erase(&target, 0, INT_MAX));
    assert_string(&target, "");
    assert(string_insert(&target, 0, &added));
    assert_string(&target, "XY");

    SeqString repeats = {"ab-ab-ab", 8};
    const SeqString ab = {"ab", 2};
    assert(string_replace_first(&repeats, 1, &ab, &added));
    assert_string(&repeats, "ab-XY-ab");
}

static void test_capacity(void)
{
    SeqString full = {0};
    memset(full.data, 'a', STRING_CAPACITY - 1);
    full.length = STRING_CAPACITY - 1;
    const SeqString b = {"b", 1};
    assert(string_insert(&full, full.length, &b));
    assert(full.length == STRING_CAPACITY);
    assert(full.data[STRING_CAPACITY - 1] == 'b');
    assert(full.data[STRING_CAPACITY] == '\0');
    char expected[STRING_CAPACITY + 1];
    memcpy(expected, full.data, sizeof(expected));
    assert(!string_insert(&full, 0, &b));
    assert(!string_concat(&full, &b, &full));
    const SeqString bc = {"bc", 2};
    assert(!string_replace_first(&full, 0, &b, &bc));
    assert_string(&full, expected);
}

static void test_linked_bf(void)
{
    StringNode text[] = {{'a', &text[1]}, {'b', &text[2]}, {'b', &text[3]},
                         {'a', &text[4]}, {'b', &text[5]}, {'a', NULL}};
    StringNode pattern[] = {{'a', &pattern[1]}, {'b', &pattern[2]}, {'a', NULL}};
    assert(linked_string_find_bf(text, pattern) == &text[3]);
    assert(linked_string_find_bf(&text[4], pattern) == NULL);
    assert(linked_string_find_bf(NULL, pattern) == NULL);
}

static void test_failure_tables(void)
{
    const SeqString pattern = {"abaabc", 6};
    const SeqString text = {"abbabaabc", 9};
    const int next[] = {-1, 0, 0, 1, 1, 2};
    const int nextval[] = {-1, 0, -1, 1, 0, 2};
    int failure[6];
    string_build_next(&pattern, failure);
    for (int j = 0; j < pattern.length; ++j)
    {
        assert(failure[j] == next[j]);
    }
    assert(string_find_kmp(&text, &pattern, 0, failure) == 3);
    string_optimize_next(&pattern, failure);
    for (int j = 0; j < pattern.length; ++j)
    {
        assert(failure[j] == nextval[j]);
    }
    assert(string_find_kmp(&text, &pattern, 0, failure) == 3);
}

static void make_binary_string(SeqString *out, int length, unsigned int bits)
{
    for (int i = 0; i < length; ++i)
    {
        out->data[i] = (bits & (1U << i)) ? 'a' : 'b';
    }
    out->length = length;
    out->data[length] = '\0';
}

static void test_matching(void)
{
    SeqString text;
    SeqString pattern;
    for (int m = 0; m <= 4; ++m)
    {
        for (unsigned int p = 0; p < (1U << m); ++p)
        {
            make_binary_string(&pattern, m, p);
            int next[4];
            int nextval[4];
            string_build_next(&pattern, next);
            memcpy(nextval, next, (size_t)m * sizeof(next[0]));
            string_optimize_next(&pattern, nextval);
            for (int n = 0; n <= 6; ++n)
            {
                for (unsigned int t = 0; t < (1U << n); ++t)
                {
                    make_binary_string(&text, n, t);
                    for (int start = 0; start <= n; ++start)
                    {
                        const char *match = strstr(text.data + start, pattern.data);
                        int expected = match == NULL ? -1 : (int)(match - text.data);
                        assert(string_find_bf(&text, &pattern, start) == expected);
                        assert(string_find_kmp(&text, &pattern, start, next) == expected);
                        assert(string_find_kmp(&text, &pattern, start, nextval) == expected);
                    }
                }
            }
        }
    }
    const SeqString empty = {0};
    assert(string_find_bf(&text, &empty, -1) == -1);
    assert(string_find_kmp(&text, &empty, -1, NULL) == -1);
    assert(string_find_bf(&text, &empty, text.length + 1) == -1);
    assert(string_find_kmp(&text, &empty, text.length + 1, NULL) == -1);
    assert(string_find_kmp(&text, &empty, text.length, NULL) == text.length);
}

int main(void)
{
    test_editing();
    test_capacity();
    test_linked_bf();
    test_failure_tables();
    test_matching();
    return 0;
}
