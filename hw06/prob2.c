#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef long long LL;

typedef struct
{
    int start;
    int end;
    LL importance;
} Node;

typedef struct
{
    Node *d;
    int sz;
} Surgery;

Surgery *surgery_create(int size)
{
    Surgery *retp = (Surgery *)calloc(1, sizeof(Surgery));
    assert(retp);
    retp->sz = size;
    retp->d = (Node *)calloc(size, sizeof(Node));
    assert(retp->d);
    return retp;
}

void surgery_destroy(Surgery *obj)
{
    if (!obj)
        return;
    if (obj->d)
        free(obj->d);
    free(obj);
}

void surgery_print(Surgery *obj)
{
    int i;
    for (i = 0; i < obj->sz; ++i)
    {
        Node *p = &obj->d[i];
        printf("%d, %d, %lld\n", p->start, p->end, p->importance);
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
    for (i = 0; i < n; ++i)
    {
        Node *p = &obj->d[i];
        scanf("%d %d %lld", &p->start, &p->end, &p->importance);
    }

    qsort(obj->d, obj->sz, sizeof(Node), compare);
    surgery_print(obj);
    surgery_destroy(obj);
    return 0;
}