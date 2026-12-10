#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 1000

typedef struct Arc
{
    int to;
    struct Arc *next;
} Arc;

static bool read_matrix(bool *matrix, int length, size_t *arc_count)
{
    *arc_count = 0;
    for (int row = 0; row < length; ++row)
    {
        for (int col = 0; col < length; ++col)
        {
            int entry;
            if (scanf("%d", &entry) != 1 || (entry != 0 && entry != 1) ||
                (row == col && entry != 0) ||
                (row > col && (entry != 0) != matrix[(size_t)col * length + row]))
            {
                return false;
            }
            matrix[(size_t)row * length + col] = entry != 0;
            *arc_count += (size_t)entry;
        }
    }
    return true;
}

static void matrix_to_list(const bool *matrix, int length, Arc **heads, Arc *arcs)
{
    size_t used = 0;
    for (int from = 0; from < length; ++from)
    {
        const bool *row = &matrix[(size_t)from * length];
        Arc **tail = &heads[from];
        for (int to = 0; to < length; ++to)
        {
            if (row[to])
            {
                Arc *arc = &arcs[used++];
                arc->to = to;
                *tail = arc;
                tail = &arc->next;
            }
        }
        *tail = NULL;
    }
}

static void dfs_matrix(const bool *matrix, int length, int from, bool *visited, int *order,
                       int *count)
{
    visited[from] = true;
    order[(*count)++] = from;
    const bool *row = &matrix[(size_t)from * length];
    for (int to = 0; to < length; ++to)
    {
        if (row[to] && !visited[to])
        {
            dfs_matrix(matrix, length, to, visited, order, count);
        }
    }
}

static void dfs_list(Arc *const *heads, int from, bool *visited, int *order, int *count)
{
    visited[from] = true;
    order[(*count)++] = from;
    for (const Arc *arc = heads[from]; arc != NULL; arc = arc->next)
    {
        if (!visited[arc->to])
        {
            dfs_list(heads, arc->to, visited, order, count);
        }
    }
}

static void print_order(const int *order, int count)
{
    for (int i = 0; i < count; ++i)
    {
        printf("%s%d", i == 0 ? "" : " ", order[i]);
    }
    putchar('\n');
}

static bool compare_traversals(const bool *matrix, Arc *const *heads, int length)
{
    bool *visited = calloc((size_t)length, sizeof(*visited));
    int *matrix_order = malloc((size_t)length * sizeof(*matrix_order));
    int *list_order = malloc((size_t)length * sizeof(*list_order));
    if (visited == NULL || matrix_order == NULL || list_order == NULL)
    {
        free(list_order);
        free(matrix_order);
        free(visited);
        return false;
    }

    int matrix_count = 0;
    int list_count = 0;
    dfs_matrix(matrix, length, 0, visited, matrix_order, &matrix_count);
    memset(visited, 0, (size_t)length * sizeof(*visited));
    dfs_list(heads, 0, visited, list_order, &list_count);
    bool match = matrix_count == list_count;
    for (int i = 0; match && i < matrix_count; ++i)
    {
        match = matrix_order[i] == list_order[i];
    }

    print_order(matrix_order, matrix_count);
    print_order(list_order, list_count);
    puts(match ? "MATCH" : "MISMATCH");
    free(list_order);
    free(matrix_order);
    free(visited);
    return true;
}

int main(void)
{
    int length;
    if (scanf("%d", &length) != 1 || length < 1 || length > MAX_VERTICES)
    {
        return EXIT_FAILURE;
    }

    bool *matrix = malloc((size_t)length * length * sizeof(*matrix));
    size_t arc_count;
    if (matrix == NULL || !read_matrix(matrix, length, &arc_count))
    {
        free(matrix);
        return EXIT_FAILURE;
    }

    Arc **heads = malloc((size_t)length * sizeof(*heads));
    Arc *arcs = arc_count == 0 ? NULL : malloc(arc_count * sizeof(*arcs));
    if (heads == NULL || (arc_count != 0 && arcs == NULL))
    {
        free(arcs);
        free(heads);
        free(matrix);
        return EXIT_FAILURE;
    }

    matrix_to_list(matrix, length, heads, arcs);
    bool success = compare_traversals(matrix, heads, length);
    free(arcs);
    free(heads);
    free(matrix);
    return success ? EXIT_SUCCESS : EXIT_FAILURE;
}
