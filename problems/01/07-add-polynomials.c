#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Term
{
    int coefficient;
    int exponent;
    struct Term *next;
} Term;

static bool read_polynomial(Term *sentinel)
{
    int length;
    if (scanf("%d", &length) != 1 || length < 0)
    {
        return false;
    }

    Term *tail = sentinel;
    for (int i = 0; i < length; ++i)
    {
        int coefficient;
        int exponent;
        if (scanf("%d%d", &coefficient, &exponent) != 2)
        {
            return false;
        }
        Term *term = malloc(sizeof *term);
        if (term == NULL)
        {
            return false;
        }
        *term = (Term){.coefficient = coefficient, .exponent = exponent, .next = NULL};
        tail->next = term;
        tail = term;
    }
    return true;
}

static void print_polynomial(const Term *sentinel)
{
    printf("head->#");
    for (const Term *term = sentinel->next; term != NULL; term = term->next)
    {
        printf("->[%d,%d]", term->coefficient, term->exponent);
    }
    puts("->NULL");
}

static void add_polynomials(Term *first, Term *second)
{
    Term **link = &first->next;
    Term *b = second->next;
    second->next = NULL;

    while (*link != NULL && b != NULL)
    {
        Term *a = *link;
        if (a->exponent < b->exponent)
        {
            link = &a->next;
        }
        else if (a->exponent > b->exponent)
        {
            Term *next = b->next;
            b->next = a;
            *link = b;
            link = &b->next;
            b = next;
        }
        else
        {
            Term *next = b->next;
            int sum = a->coefficient + b->coefficient;
            free(b);
            b = next;
            if (sum == 0)
            {
                *link = a->next;
                free(a);
            }
            else
            {
                a->coefficient = sum;
                link = &a->next;
            }
        }
    }
    if (*link == NULL)
    {
        *link = b;
    }
}

static void destroy_polynomial(Term *term)
{
    while (term != NULL)
    {
        Term *next = term->next;
        free(term);
        term = next;
    }
}

int main(void)
{
    Term first = {0};
    Term second = {0};
    if (!read_polynomial(&first) || !read_polynomial(&second))
    {
        destroy_polynomial(first.next);
        destroy_polynomial(second.next);
        return EXIT_FAILURE;
    }

    add_polynomials(&first, &second);
    print_polynomial(&first);
    print_polynomial(&second);
    destroy_polynomial(first.next);
    return EXIT_SUCCESS;
}
