#include <stdio.h>
#include <stdlib.h>

typedef long long LL;

typedef struct
{
    int start;
    int end;
    LL importance;
} Surgery;

static int cmp_by_end(const void *a, const void *b)
{
    const Surgery *s1 = (const Surgery *)a;
    const Surgery *s2 = (const Surgery *)b;
    if (s1->end != s2->end)
    {
        return (s1->end < s2->end) ? -1 : 1;
    }
    if (s1->start != s2->start)
    {
        return (s1->start < s2->start) ? -1 : 1;
    }
    return 0;
}

/*
 * Return the largest 1-based index j in [1..hi] such that
 * arr[j - 1].end <= target_start, or 0 if no such surgery exists.
 */
static int find_last_compatible(const Surgery *arr, int hi, int target_start)
{
    int lo = 1;
    int ans = 0;

    while (lo <= hi)
    {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid - 1].end <= target_start)
        {
            ans = mid;
            lo = mid + 1;
        }
        else
        {
            hi = mid - 1;
        }
    }
    return ans;
}

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("0\n");
        return 0;
    }

    Surgery *arr = (Surgery *)malloc(sizeof(Surgery) * n);
    LL *dp = (LL *)calloc(n + 1, sizeof(LL));
    if (!arr || !dp)
    {
        free(arr);
        free(dp);
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        scanf("%d %d %lld", &arr[i].start, &arr[i].end, &arr[i].importance);
    }

    qsort(arr, n, sizeof(Surgery), cmp_by_end);

    dp[0] = 0;
    for (int i = 1; i <= n; i++)
    {
        int prev = find_last_compatible(arr, i - 1, arr[i - 1].start);
        LL take = dp[prev] + arr[i - 1].importance;
        LL skip = dp[i - 1];
        dp[i] = (take > skip) ? take : skip;
    }

    printf("%lld\n", dp[n]);

    free(dp);
    free(arr);
    return 0;
}