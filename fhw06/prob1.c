#include <stdio.h>
#include <stdlib.h>

static void merge_ascending(const int *src, int *dst, int left, int mid, int right)
{
    /* Both [left..mid] and [mid+1..right] are descending from the previous level */
    int i = mid;
    int j = right;
    int k = left;

    while (i >= left && j > mid)
    {
        if (src[i] <= src[j])
        {
            dst[k++] = src[i--];
        }
        else
        {
            dst[k++] = src[j--];
        }
    }
    while (i >= left)
    {
        dst[k++] = src[i--];
    }
    while (j > mid)
    {
        dst[k++] = src[j--];
    }
}

static void merge_descending(const int *src, int *dst, int left, int mid, int right)
{
    /* Both [left..mid] and [mid+1..right] are ascending from the previous level */
    int i = mid;
    int j = right;
    int k = left;

    while (i >= left && j > mid)
    {
        if (src[i] >= src[j])
        {
            dst[k++] = src[i--];
        }
        else
        {
            dst[k++] = src[j--];
        }
    }
    while (i >= left)
    {
        dst[k++] = src[i--];
    }
    while (j > mid)
    {
        dst[k++] = src[j--];
    }
}

static void reverse_copy(const int *src, int *dst, int left, int right)
{
    int k = left;
    for (int i = right; i >= left; i--)
    {
        dst[k++] = src[i];
    }
}

static void print_array(const int *arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        if (i > 0)
            putchar(' ');
        printf("%d", arr[i]);
    }
    putchar('\n');
}

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1 || n <= 0)
        return 0;

    int *src = (int *)malloc(sizeof(int) * n);
    int *dst = (int *)malloc(sizeof(int) * n);
    if (!src || !dst)
    {
        free(src);
        free(dst);
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &src[i]);
    }

    int level = 1;
    for (int width = 1; width < n; width *= 2)
    {
        int ascending = (level % 2 == 1);

        for (int left = 0; left < n; left += 2 * width)
        {
            int mid = left + width - 1;
            if (mid >= n - 1)
            {
                /* Unpaired subarray: reverse to match the current level's order */
                reverse_copy(src, dst, left, n - 1);
            }
            else
            {
                int right = left + 2 * width - 1;
                if (right >= n)
                    right = n - 1;

                if (ascending)
                {
                    merge_ascending(src, dst, left, mid, right);
                }
                else
                {
                    merge_descending(src, dst, left, mid, right);
                }
            }
        }

        print_array(dst, n);

        /* Swap buffers instead of copying dst back to src */
        int *tmp = src;
        src = dst;
        dst = tmp;
        level++;
    }

    free(src);
    free(dst);
    return 0;
}