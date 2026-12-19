#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct
{
    int sz;
    int *arr;
    int *tmp;
} Sorting;

/**
 * @brief Create 1-based array
 */
Sorting *sorting_create(int n)
{
    Sorting *retp = calloc(1, sizeof(Sorting));
    assert(retp);
    retp->sz = n;
    retp->arr = calloc(n + 1, sizeof(int));
    assert(retp->arr);
    retp->tmp = calloc(n + 1, sizeof(int));
    assert(retp->tmp);
    return retp;
}

void sorting_destroy(Sorting *obj)
{
    if (!obj)
        return;
    if (obj->arr)
        free(obj->arr);
    if (obj->tmp)
        free(obj->tmp);
    free(obj);
}

/**
 * @brief merge ascending list[i..m] and list[m + 1..n]
 */
void merge_ascending(int *list, int *sorted, int i, int m, int n)
{
    int j, k, pos = i, t;
    int width = (i == m);

    if (width)
    {
        j = i;
        k = m + 1;

        while (j <= m && k <= n)
        {
            if (list[j] <= list[k])
                sorted[pos++] = list[j++];
            else
                sorted[pos++] = list[k++];
        }

        if (j <= m)
            for (t = j; t <= m; ++t)
                sorted[pos++] = list[t];
        else
            for (t = k; t <= n; ++t)
                sorted[pos++] = list[t];
    }
    else
    {
        j = m;
        k = n;
        while (j >= i && k >= m + 1)
        {
            if (list[j] <= list[k])
                sorted[pos++] = list[j--];
            else
                sorted[pos++] = list[k--];
        }

        if (j >= i)
            for (t = j; t >= i; --t)
                sorted[pos++] = list[t];
        else
            for (t = k; t >= m + 1; --t)
                sorted[pos++] = list[t];
    }
}

/**
 * @brief merge descending list[i..m] and list[m + 1..n]
 */
void merge_descending(int *list, int *sorted, int i, int m, int n)
{
    int j = m, k = n, pos = i, t;
    // while (i <= m && j <= n)
    while (j >= i && k >= m + 1)
    {
        if (list[j] >= list[k])
            sorted[pos++] = list[j--];
        else
            sorted[pos++] = list[k--];
    }

    if (j >= i)
        for (t = j; t >= i; --t)
            sorted[pos++] = list[t];
    else
        for (t = k; t >= m + 1; --t)
            sorted[pos++] = list[t];
}

void sorting_swap(Sorting *obj)
{
    int *p = obj->arr;
    obj->arr = obj->tmp;
    obj->tmp = p;
}

void sorting_print(int *list, int size)
{
    for (int i = 1; i <= size; ++i)
        printf("%d%s", list[i], (i < size) ? " " : "\n");
}

void merge_pass(int *list, int *sorted, int n, int width)
{
    int i, j;
    int is_decending,
        tmp = width, cnt = 0;
    while (tmp)
    {
        ++cnt;
        tmp >>= 1;
    }

    if (cnt & 1)
        is_decending = 0;
    else
        is_decending = 1;

    for (i = 1; i <= n - 2 * width + 1; i += 2 * width)
    {
        if (0 == is_decending)
            merge_ascending(list, sorted, i, i + width - 1, i + 2 * width - 1);
        else
            merge_descending(list, sorted, i, i + width - 1, i + 2 * width - 1);
    }

    if (i + width - 1 < n)
    {
        if (0 == is_decending)
            merge_ascending(list, sorted, i, i + width - 1, n);
        else
            merge_descending(list, sorted, i, i + width - 1, n);
    }
    else
    {
        // if (0 == is_decending)
        // {
        //     for (j = i; j <= n; ++j)
        //         sorted[j] = list[j];
        // }
        // else
        // {
            for (j = i; j <= n; ++j)
                sorted[j] = list[n + i - j];
        // }
    }
}

void sorting_merge(Sorting *obj)
{
    int width = 1;
    while (width < obj->sz)
    {
        merge_pass(obj->arr, obj->tmp, obj->sz, width);
        sorting_swap(obj);
        sorting_print(obj->arr, obj->sz);
        width *= 2;
    }
}

int main()
{
    int n; // the number of elements in the array
    int i;

    if (1 != scanf("%d", &n))
    {
        perror("Expect an input for the number of elements in the array");
        return EXIT_FAILURE;
    }

    Sorting *obj = sorting_create(n);
    for (i = 1; i <= n; ++i)
    {
        scanf("%d", obj->arr + i);
    }

    sorting_merge(obj);
    sorting_destroy(obj);

    return 0;
}