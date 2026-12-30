#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef long long LL;

/* Adjacency list stored with compressed arrays (2 * M directed edges) */
typedef struct
{
    int n;
    int *head;
    int *to;
    LL *weight;
    int *next;
    int edge_cnt;
} Graph;

typedef struct
{
    LL dist;
    int exit_id;
    int edges;
    int u;
} HeapNode;

typedef struct
{
    HeapNode *data;
    int size;
    int capacity;
} MinHeap;

/* ---------- Graph helpers ---------- */

static Graph *graph_create(int n, int m)
{
    Graph *g = (Graph *)malloc(sizeof(Graph));
    g->n = n;
    g->edge_cnt = 0;
    g->head = (int *)malloc(sizeof(int) * n);
    g->to = (int *)malloc(sizeof(int) * (2 * m));
    g->weight = (LL *)malloc(sizeof(LL) * (2 * m));
    g->next = (int *)malloc(sizeof(int) * (2 * m));
    for (int i = 0; i < n; i++)
    {
        g->head[i] = -1;
    }
    return g;
}

static void graph_add_directed(Graph *g, int u, int v, LL w)
{
    int e = g->edge_cnt++;
    g->to[e] = v;
    g->weight[e] = w;
    g->next[e] = g->head[u];
    g->head[u] = e;
}

static void graph_destroy(Graph *g)
{
    free(g->head);
    free(g->to);
    free(g->weight);
    free(g->next);
    free(g);
}

/* ---------- Min-Heap helpers ---------- */

/* Tie-breaking order: (1) smaller dist, (2) smaller exit_id, (3) fewer edges */
static int is_better_tuple(LL d1, int ex1, int ed1, LL d2, int ex2, int ed2)
{
    if (d1 != d2)
        return d1 < d2;
    if (ex1 != ex2)
        return ex1 < ex2;
    return ed1 < ed2;
}

static int is_better(const HeapNode *a, const HeapNode *b)
{
    return is_better_tuple(a->dist, a->exit_id, a->edges,
                           b->dist, b->exit_id, b->edges);
}

static void swap_node(HeapNode *a, HeapNode *b)
{
    HeapNode tmp = *a;
    *a = *b;
    *b = tmp;
}

static MinHeap *heap_create(int capacity)
{
    MinHeap *h = (MinHeap *)malloc(sizeof(MinHeap));
    h->data = (HeapNode *)malloc(sizeof(HeapNode) * capacity);
    h->size = 0;
    h->capacity = capacity;
    return h;
}

static void heap_push(MinHeap *h, LL dist, int exit_id, int edges, int u)
{
    if (h->size == h->capacity)
    {
        h->capacity *= 2;
        h->data = (HeapNode *)realloc(h->data, sizeof(HeapNode) * h->capacity);
    }
    int idx = h->size++;
    h->data[idx].dist = dist;
    h->data[idx].exit_id = exit_id;
    h->data[idx].edges = edges;
    h->data[idx].u = u;

    while (idx > 0)
    {
        int parent = (idx - 1) / 2;
        if (!is_better(&h->data[idx], &h->data[parent]))
            break;
        swap_node(&h->data[idx], &h->data[parent]);
        idx = parent;
    }
}

static int heap_pop(MinHeap *h, HeapNode *out)
{
    if (h->size == 0)
        return 0;
    *out = h->data[0];
    h->data[0] = h->data[--h->size];

    int idx = 0;
    while (1)
    {
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        int best = idx;

        if (left < h->size && is_better(&h->data[left], &h->data[best]))
        {
            best = left;
        }
        if (right < h->size && is_better(&h->data[right], &h->data[best]))
        {
            best = right;
        }
        if (best == idx)
            break;
        swap_node(&h->data[idx], &h->data[best]);
        idx = best;
    }
    return 1;
}

static void heap_destroy(MinHeap *h)
{
    free(h->data);
    free(h);
}

int main(void)
{
    int n, m;
    if (scanf("%d", &n) != 1)
        return 0;
    if (scanf("%d", &m) != 1)
        return 0;

    Graph *g = graph_create(n, m);
    for (int i = 0; i < m; i++)
    {
        int u, v;
        LL w;
        if (scanf("%d %d %lld", &u, &v, &w) != 3)
            break;
        graph_add_directed(g, u, v, w);
        graph_add_directed(g, v, u, w);
    }

    LL *dist = (LL *)malloc(sizeof(LL) * n);
    int *best_exit = (int *)malloc(sizeof(int) * n);
    int *edges = (int *)malloc(sizeof(int) * n);
    int *next_node = (int *)malloc(sizeof(int) * n);
    unsigned char *is_exit = (unsigned char *)calloc(n, sizeof(unsigned char));

    for (int i = 0; i < n; i++)
    {
        dist[i] = LLONG_MAX;
        best_exit[i] = INT_MAX;
        edges[i] = INT_MAX;
        next_node[i] = -1;
    }

    int k;
    if (scanf("%d", &k) != 1)
    {
        free(dist);
        free(best_exit);
        free(edges);
        free(next_node);
        free(is_exit);
        graph_destroy(g);
        return 0;
    }

    MinHeap *pq = heap_create(2 * m + n + 5);
    for (int i = 0; i < k; i++)
    {
        int ex;
        if (scanf("%d", &ex) != 1)
            break;
        /* Ignore duplicate exit IDs */
        if (ex >= 0 && ex < n && !is_exit[ex])
        {
            is_exit[ex] = 1;
            dist[ex] = 0;
            best_exit[ex] = ex;
            edges[ex] = 0;
            next_node[ex] = ex;
            heap_push(pq, 0, ex, 0, ex);
        }
    }

    /* Multi-source Dijkstra from all safe exits */
    HeapNode cur;
    while (heap_pop(pq, &cur))
    {
        if (cur.dist > dist[cur.u] ||
            cur.exit_id > best_exit[cur.u] ||
            cur.edges > edges[cur.u])
        {
            continue;
        }

        for (int e = g->head[cur.u]; e != -1; e = g->next[e])
        {
            int v = g->to[e];
            LL nd = cur.dist + g->weight[e];
            int nex = cur.exit_id;
            int ned = cur.edges + 1;

            if (is_better_tuple(nd, nex, ned, dist[v], best_exit[v], edges[v]))
            {
                dist[v] = nd;
                best_exit[v] = nex;
                edges[v] = ned;
                next_node[v] = cur.u;
                heap_push(pq, nd, nex, ned, v);
            }
            else if (nd == dist[v] && nex == best_exit[v] && ned == edges[v] &&
                     cur.u < next_node[v])
            {
                /* Rule 4: lexicographically smallest path from v toward the exit */
                next_node[v] = cur.u;
            }
        }
    }

    /* Output results for locations 0 .. N-1 */
    for (int i = 0; i < n; i++)
    {
        printf("Location %d:\n", i);
        if (dist[i] == LLONG_MAX)
        {
            printf("Nearest Exit: None\n");
            printf("Path:\nNone\n");
            printf("Distance: -1\n");
        }
        else
        {
            printf("Nearest Exit: %d\n", best_exit[i]);
            printf("Path:\n%d", i);
            int u = i;
            while (u != best_exit[i])
            {
                u = next_node[u];
                printf(" -> %d", u);
            }
            printf("\nDistance: %lld\n", dist[i]);
        }
        if (i < n - 1)
        {
            putchar('\n');
        }
    }

    heap_destroy(pq);
    free(is_exit);
    free(next_node);
    free(edges);
    free(best_exit);
    free(dist);
    graph_destroy(g);
    return 0;
}