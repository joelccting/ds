#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef long long LL;

typedef struct
{
    int sn;
    int start;
    int end;
    LL importance;
} Node;

typedef struct
{
    Node *d;
    int sz;
    LL *dp;
} Surgery;

Surgery *surgery_create(int size)
{
    Surgery *retp = (Surgery *)calloc(1, sizeof(Surgery));
    assert(retp);
    retp->sz = size;
    retp->d = (Node *)calloc(size + 1, sizeof(Node));
    assert(retp->d);
    retp->dp = (LL *)calloc(size + 1, sizeof(LL));
    assert(retp->dp);
    return retp;
}

void surgery_destroy(Surgery *obj)
{
    if (!obj)
        return;
    if (obj->d)
        free(obj->d);
    if (obj->dp)
        free(obj->dp);
    free(obj);
}

void surgery_print(Surgery *obj)
{
    int i;
    for (i = 1; i <= obj->sz; ++i)
    {
        Node *p = &obj->d[i];
        printf("%d: %d, %d, %lld\n", p->sn, p->start, p->end, p->importance);
    }
}

int compare(const void *a, const void *b)
{
    Node *pa = (Node *)a;
    Node *pb = (Node *)b;

    if (pa->end < pb->end)
        return -1;
    else if (pa->end > pb->end)
        return 1;
    return 0;
}

/**
 * @brief find from d[1, 2, ... , idx-1] the previous node whose end time is earlier than the current start time
 * @param[in] d Pointer to the schedule
 * @param[in] idx the index of the current node 
 * @return 0 if fail to find; otherwise if succeed
 */
int find_prev(const Node *d, int idx)
{
    int lo = 1, hi = idx - 1, mid, ans = 0;
    while (lo <= hi)
    {
        mid = lo + (hi - lo) / 2;

        if (d[mid].end <= d[idx].start)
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

int main()
{
    int n, // the total number of surgeries
        i;

    if (1 != scanf("%d", &n))
    {
        perror("Wrong input");
        return 0;
    }

    Surgery *obj = surgery_create(n);
    for (i = 1; i <= n; ++i)
    {
        Node *p = &obj->d[i];
        p->sn = i;
        scanf("%d %d %lld", &p->start, &p->end, &p->importance);
    }

    qsort(obj->d + 1, obj->sz, sizeof(Node), compare);

    LL *dp = obj->dp;
    for (i = 1; i <= n; ++i)
    {
        int prev = find_prev(obj->d, i);
        if (dp[i - 1] >= dp[prev] + obj->d[i].importance)
            dp[i] = dp[i - 1];
        else
            dp[i] = dp[prev] + obj->d[i].importance;
    }
    // surgery_print(obj);
    printf("%lld", dp[n]);
    surgery_destroy(obj);
    return 0;
}