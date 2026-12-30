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
    int edges;
    int u;
} HeapNode;

typedef struct
{
    HeapNode *data;
    int size;
    int capacity;
} MinHeap;

typedef struct
{
    int n;
    LL *dist;
    int *edges;
    int *next_node;
} DijkstraResult;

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

static int is_better(const HeapNode *a, const HeapNode *b)
{
    if (a->dist != b->dist)
        return a->dist < b->dist;
    return a->edges < b->edges;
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

static void heap_reset(MinHeap *h)
{
    h->size = 0;
}

static void heap_push(MinHeap *h, LL dist, int edges, int u)
{
    if (h->size == h->capacity)
    {
        h->capacity *= 2;
        h->data = (HeapNode *)realloc(h->data, sizeof(HeapNode) * h->capacity);
    }
    int idx = h->size++;
    h->data[idx].dist = dist;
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

/* ---------- Dijkstra helpers ---------- */

static DijkstraResult *dr_create(int n)
{
    DijkstraResult *dr = (DijkstraResult *)malloc(sizeof(DijkstraResult));
    dr->n = n;
    dr->dist = (LL *)malloc(sizeof(LL) * n);
    dr->edges = (int *)malloc(sizeof(int) * n);
    dr->next_node = (int *)malloc(sizeof(int) * n);
    return dr;
}

static void dr_reset(DijkstraResult *dr)
{
    for (int i = 0; i < dr->n; i++)
    {
        dr->dist[i] = LLONG_MAX;
        dr->edges[i] = INT_MAX;
        dr->next_node[i] = -1;
    }
}

static void dr_destroy(DijkstraResult *dr)
{
    free(dr->dist);
    free(dr->edges);
    free(dr->next_node);
    free(dr);
}

/*
 * Run Dijkstra backwards from `dest` to `start`.
 * Since all edge weights are positive, stopping once `start` is popped
 * preserves optimality for distance, edge count, and lexicographical order.
 */
static void run_dijkstra(const Graph *g, MinHeap *pq, DijkstraResult *dr, int start, int dest)
{
    dr_reset(dr);
    heap_reset(pq);

    dr->dist[dest] = 0;
    dr->edges[dest] = 0;
    dr->next_node[dest] = dest;
    heap_push(pq, 0, 0, dest);

    HeapNode cur;
    while (heap_pop(pq, &cur))
    {
        if (cur.dist > dr->dist[cur.u] ||
            (cur.dist == dr->dist[cur.u] && cur.edges > dr->edges[cur.u]))
        {
            continue;
        }
        if (cur.u == start)
        {
            break;
        }

        for (int e = g->head[cur.u]; e != -1; e = g->next[e])
        {
            int v = g->to[e];
            LL nd = cur.dist + g->weight[e];
            int ne = cur.edges + 1;

            if (nd < dr->dist[v] || (nd == dr->dist[v] && ne < dr->edges[v]))
            {
                dr->dist[v] = nd;
                dr->edges[v] = ne;
                dr->next_node[v] = cur.u;
                heap_push(pq, nd, ne, v);
            }
            else if (nd == dr->dist[v] && ne == dr->edges[v] && cur.u < dr->next_node[v])
            {
                dr->next_node[v] = cur.u;
            }
        }
    }
}

static void print_segment(const DijkstraResult *dr, int from, int to)
{
    int cur = from;
    while (cur != to)
    {
        cur = dr->next_node[cur];
        printf(" -> %d", cur);
    }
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

    int q;
    if (scanf("%d", &q) != 1)
    {
        graph_destroy(g);
        return 0;
    }

    MinHeap *pq = heap_create(2 * m + 5);
    DijkstraResult *dr1 = dr_create(n);
    DijkstraResult *dr2 = dr_create(n);

    for (int i = 0; i < q; i++)
    {
        int mode;
        if (scanf("%d", &mode) != 1)
            break;

        if (mode == 1)
        {
            int start, dest;
            scanf("%d %d", &start, &dest);
            run_dijkstra(g, pq, dr1, start, dest);

            if (dr1->dist[start] == LLONG_MAX)
            {
                printf("No Path\n");
            }
            else
            {
                printf("Shortest Path:\n%d", start);
                print_segment(dr1, start, dest);
                printf("\nTotal Distance: %lld\n", dr1->dist[start]);
            }
        }
        else if (mode == 2)
        {
            int start, via, dest;
            scanf("%d %d %d", &start, &via, &dest);
            run_dijkstra(g, pq, dr1, start, via);
            run_dijkstra(g, pq, dr2, via, dest);

            if (dr1->dist[start] == LLONG_MAX || dr2->dist[via] == LLONG_MAX)
            {
                printf("No Path\n");
            }
            else
            {
                printf("Shortest Path:\n%d", start);
                print_segment(dr1, start, via);
                print_segment(dr2, via, dest);
                printf("\nTotal Distance: %lld\n", dr1->dist[start] + dr2->dist[via]);
            }
        }

        if (i < q - 1)
        {
            putchar('\n');
        }
    }

    dr_destroy(dr1);
    dr_destroy(dr2);
    heap_destroy(pq);
    graph_destroy(g);
    return 0;
}