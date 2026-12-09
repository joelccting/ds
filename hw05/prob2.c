#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <limits.h>

typedef long long LL;

#if defined(DEBUG)
#define dbg(x)                     \
    do                             \
    {                              \
        printf("D:%d ", __LINE__); \
        printf x;                  \
    } while (0)
#else
#define dbg(x)
#endif

#define err(x)                     \
    do                             \
    {                              \
        printf("E:%d ", __LINE__); \
        printf x;                  \
    } while (0)

/* edge e goes from vertex u to vertex v with weight w */
typedef struct
{
    int *head;  // head[u] = e
    int *to;    // to[e] = v
    LL *weight; // weight[e] = w
    int *next;  // next[e] =
} Graph;

/**
 * @brief Create graph object
 * @param[in] N The number of locations/vertices
 * @param[in] M The number of roads/edges
 * @return Pointer to the object
 */
Graph *graph_create(int N, int M)
{
    Graph *retp = NULL;
    retp = (Graph *)calloc(1, sizeof(Graph));
    assert(retp);
    retp->head = (int *)calloc(N, sizeof(int));
    assert(retp->head);
    for (int i = 0; i < N; ++i)
        retp->head[i] = -1;

    retp->to = (int *)calloc(2 * M, sizeof(int));
    assert(retp->to);

    retp->weight = (LL *)calloc(2 * M, sizeof(LL));
    assert(retp->weight);

    retp->next = (int *)calloc(2 * M, sizeof(int));
    assert(retp->next);
    return retp;
}

/**
 * @brief Add a road/edge to the graph
 * @param[in] obj Pointer to the object
 * @param[in] from vertex ID
 * @param[in] to vertex ID
 * @param[in] dist distance of an edge
 */
void graph_add_edge(Graph *obj, int from, int to, int dist, int edge)
{
    obj->next[edge] = obj->head[from];
    obj->head[from] = edge;
    obj->to[edge] = to;
    obj->weight[edge] = dist;
}

/**
 * @brief Free allocated memory
 * @param[in] obj Pointer to the object
 * @return None
 */
void graph_destroy(Graph *obj)
{
    if (!obj)
        return;
    if (obj->head)
        free(obj->head);
    if (obj->to)
        free(obj->to);
    if (obj->weight)
        free(obj->weight);
    if (obj->next)
        free(obj->next);
    free(obj);
}

typedef struct
{
    LL dist;
    int edges;
    int u;
    int v;
} Node;

typedef struct priority_queue
{
    int size;
    int capacity;
    Node *data;
} PriorityQueue;

/**
 * @brief Create a priority queue
 * @param[in] capacity Capacity of the priority queue
 * @return Pointer to the object
 */
PriorityQueue *pq_create(int capacity)
{
    PriorityQueue *retp = NULL;
    retp = (PriorityQueue *)calloc(1, sizeof(PriorityQueue));
    assert(retp);
    retp->capacity = capacity;
    retp->data = (Node *)calloc(capacity, sizeof(Node));
    assert(retp->data);
    return retp;
}

/**
 * @brief Release allocated memory
 * @param[in] obj Pointer to the object
 * @return None
 */
void pq_destroy(PriorityQueue *obj)
{
    if (!obj)
        return;
    free(obj->data);
    free(obj);
}

/**
 * @brief Reset priority queue
 * @param[in] obj Pointer to the object
 * @return None
 */
void pq_reset(PriorityQueue *obj)
{
    if (!obj)
    {
        err(("Null pointer\n"));
        return;
    }

    obj->size = 0;
}

/**
 * @brief Compare the priority
 * @param[in] a Pointer to an object
 * @param[in] b Pointer to the other object
 * @return 1 if a < b; 0 otherwise
 */
int is_better(Node *a, Node *b)
{
    return ((a->dist < b->dist) || (a->dist == b->dist && a->v < b->v) || (a->dist == b->dist && a->v == b->v && a->edges < b->edges));
}

/**
 * @brief Swap two nodes
 * @param[in] a Pointer to a node
 * @param[in] b Pointer to the other node
 * @return None
 */
void swap(Node *a, Node *b)
{
    if (!a || !b)
    {
        err(("Null pointer\n"));
        return;
    }
    Node tmp = *a;
    *a = *b;
    *b = tmp;
}

/**
 * @brief Move a node upward
 * @param[in] obj Pointer to the priority queue
 * @param[in] idx the start index
 * @return None
 */
static void sift_up(PriorityQueue *obj, int idx)
{
    if (!obj)
    {
        err(("Null pointer\n"));
        return;
    }

    int parent = (idx - 1) / 2;
    if (idx > 0 && is_better(obj->data + idx, obj->data + parent))
    {
        swap(obj->data + idx, obj->data + parent);
        sift_up(obj, parent);
    }
}

/**
 * @brief Move a node downward
 * @param[in] obj Pointer to the priority queue
 * @param[in] idx the start index
 * @return None
 */
static void sift_down(PriorityQueue *obj, int idx)
{
    if (!obj)
    {
        err(("Null pointer\n"));
        return;
    }

    int parent = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < obj->size && is_better(obj->data + left, obj->data + parent))
    {
        parent = left;
    }

    if (right < obj->size && is_better(obj->data + right, obj->data + parent))
    {
        parent = right;
    }

    if (parent != idx)
    {
        swap(obj->data + idx, obj->data + parent);
        sift_down(obj, parent);
    }
}

/**
 * @brief Add a new node to a priority queue
 * @param[in] obj Pointer to the priority queue
 * @param[in] node Pointer to a node
 * @return None
 */
void pq_push(PriorityQueue *obj, Node *node)
{
    if (!obj || !node)
    {
        err(("Null pointer\n"));
        return;
    }

    obj->data[obj->size] = *node;
    sift_up(obj, obj->size);
    ++obj->size;
}

/**
 * @brief Pop from a min-heap
 * @param[in] obj Pointer to the object
 * @param[out] ret The top node
 * @return 0 if failure; nonzero if success
 */
int pq_pop(PriorityQueue *obj, Node *ret)
{
    if (!obj || !ret)
    {
        err(("Null pointer\n"));
        return 0;
    }

    if (obj->size == 0)
    {
        return 0;
    }

    *ret = obj->data[0];
    obj->data[0] = obj->data[--obj->size];
    if (obj->size > 0)
        sift_down(obj, 0);

    return 1;
}

typedef struct
{
    int capacity;
    LL *dist;
    int *edges;
    int *next_node;
    int *exit_id;
} Dijkstra;

/**
 * @brief Reset
 * @param[in] obj Pointer to dijstra algorithm
 * @return None
 */
void dijkstra_reset(Dijkstra *obj)
{
    for (int i = 0; i < obj->capacity; ++i)
    {
        obj->dist[i] = LLONG_MAX;
        obj->edges[i] = INT_MAX;
        obj->next_node[i] = INT_MAX;
        obj->exit_id[i] = INT_MAX;
    }
}

/**
 * @brief Init
 * @param[in] obj Pointer to dijstra algorithm
 * @param[in] dest Destination
 * @return None
 */
void dijkstra_init(Dijkstra *obj, int dest)
{
    if (!obj)
    {
        err(("Null pointer\n"));
        return;
    }

    if (dest >= obj->capacity)
    {
        err(("Wrong dest %d", dest));
        return;
    }

    obj->dist[dest] = 0;
    obj->edges[dest] = 0;
    obj->next_node[dest] = dest;
    obj->exit_id[dest] = 0;
}

/**
 * @brief Create the object
 * @param[in] capacity Capacity of nodes
 * @return Pointer to the object
 */
Dijkstra *dijkstra_create(int capacity)
{
    Dijkstra *retp = (Dijkstra *)calloc(1, sizeof(Dijkstra));
    assert(retp);
    retp->capacity = capacity;
    retp->dist = (LL *)calloc(capacity, sizeof(LL));
    assert(retp->dist);
    retp->edges = (int *)calloc(capacity, sizeof(int));
    assert(retp->edges);
    retp->next_node = (int *)calloc(capacity, sizeof(int));
    assert(retp->next_node);
    retp->exit_id = (int *)calloc(capacity, sizeof(int));
    assert(retp->exit_id);
    return retp;
}

/**
 * @brief Free the allocated memory
 * @param[in] obj Pointer to the object
 * @return None
 */
void dijkstra_destroy(Dijkstra *obj)
{
    if (!obj)
    {
        err(("Null pointer\n"));
        return;
    }

    free(obj->dist);
    free(obj->edges);
    free(obj->next_node);
    free(obj->exit_id);
    free(obj);
}

/** @brief Add an exit
 * @param[in] obj Pointer to the object
 * @param[in] pq Pointer to priority queue
 * @param[in] ex exit id
 * @return None
 */
void dijkstra_add_exit(Dijkstra *obj, PriorityQueue *pq, int ex)
{
    dbg(("\n"));
    obj->dist[ex] = 0;
    obj->exit_id[ex] = ex;
    obj->edges[ex] = 0;
    obj->next_node[ex] = ex;
    Node seed = {.dist = 0, .edges = 0, .u = ex, .v = ex};
    pq_push(pq, &seed);
}

/**
 * @brief dijkstra algorithm
 * @param[in] obj Pointer to the object
 * @param[in] pq Pointer to a priority queue
 * @param[in] g Pointer to a graph
 * @param[in] start Start vertex
 * @param[in] dest End vertex
 * @return None
 */
void dijkstra(Dijkstra *obj, PriorityQueue *pq, Graph *g)
{
    Node curr, n;

    dbg(("\n"));
    while (pq_pop(pq, &curr))
    {
        if ((obj->dist[curr.u] < curr.dist) || (obj->dist[curr.u] == curr.dist && obj->exit_id[curr.u] < curr.v) || (obj->dist[curr.u] == curr.dist && obj->exit_id[curr.u] == curr.v && obj->edges[curr.u] < curr.edges))
            continue;

        for (int e = g->head[curr.u]; e != -1; e = g->next[e])
        {
            int v = g->to[e];
            LL new_dist = obj->dist[curr.u] + g->weight[e];
            int cand_exit = obj->exit_id[curr.u];
            int new_edges = obj->edges[curr.u] + 1;

            if (new_dist < obj->dist[v])
            {
                n.dist = obj->dist[v] = new_dist;
                n.v = obj->exit_id[v] = cand_exit;
                n.edges = obj->edges[v] = new_edges;
                obj->next_node[v] = curr.u;
                n.u = v;
                pq_push(pq, &n);
            }
            else if (new_dist == obj->dist[v] && cand_exit < obj->exit_id[v])
            {
                n.dist = new_dist;
                n.v = obj->exit_id[v] = cand_exit;
                n.edges = obj->edges[v] = new_edges;
                obj->next_node[v] = curr.u;
                n.u = v;
                pq_push(pq, &n);
            }
            else if (new_dist == obj->dist[v] && cand_exit == obj->exit_id[v] && new_edges < obj->edges[v])
            {
                n.dist = new_dist;
                n.v = cand_exit;
                n.edges = obj->edges[v] = new_edges;
                obj->next_node[v] = curr.u;
                n.u = v;
                pq_push(pq, &n);
            }
            else if (new_dist == obj->dist[v] && cand_exit == obj->exit_id[v] && new_edges == obj->edges[v] && curr.u < obj->next_node[v])
            {
                obj->next_node[v] = curr.u;
            }
        }
    }
}

/**
 * @brief print the result
 * @param[in] obj Pointer to the object
 * @return None
 */
void dijkstra_print(Dijkstra *obj, int start)
{
    if (!obj)
    {
        err(("Null pointer\n"));
        return;
    }

    dbg(("\n"));

    printf("Location %d:\n", start);
    if (obj->exit_id[start] == INT_MAX)
    {
        printf("Nearest Exit: None\n");
        printf("Path:\nNone\n");
        printf("Distance: -1\n");
    }
    else
    {
        printf("Nearest Exit: %d\n", obj->exit_id[start]);

        printf("Path:\n%d", start);
        int curr = start;
        while (curr != obj->exit_id[curr])
        {
            curr = obj->next_node[curr];
            printf(" -> %d", curr);
        }

        printf("\nDistance: %lld\n", obj->dist[start]);
    }
}

int main()
{
    int N, // number of locations on campus
        M, // number of roads
        K; // number of safe exits

    /* Get the number of locations on campus */
    if (1 != scanf("%d", &N))
    {
        err(("Wrong input\n"));
        return 0;
    }

    /* Get the number of roads */
    if (1 != scanf("%d", &M))
    {
        err(("Wrong input\n"));
        return 0;
    }

    Graph *g = graph_create(N, M);

    /* Get triplet of roads: from-location, to-location, distance */
    int idx = 0, fromv, tov, distance;
    for (int i = 0; i < M; ++i)
    {
        if (3 != scanf("%d%d%d", &fromv, &tov, &distance))
        {
            err(("Wrong input\n"));
            return 0;
        }

        graph_add_edge(g, fromv, tov, distance, idx++);
        graph_add_edge(g, tov, fromv, distance, idx++);
    }

    PriorityQueue *pq = pq_create(2 * M + N + 1);
    pq_reset(pq);
    Dijkstra *dk = dijkstra_create(N);
    dijkstra_reset(dk);

    /* Get safe exits */
    if (1 != scanf("%d", &K))
    {
        err(("Wrong input\n"));
        return 0;
    }

    int ex;
    for (int i = 0; i < K; ++i)
    {
        scanf("%d", &ex);
        if (dk->dist[ex] == 0)
        {
            continue;
        }
        else
        {
            dijkstra_add_exit(dk, pq, ex);
        }
    }

    dijkstra(dk, pq, g);

    for (int i = 0; i < N; ++i)
    {
        dijkstra_print(dk, i);
        printf("%s", (i < N - 1) ? "\n" : "");
    }

    dijkstra_destroy(dk);
    pq_destroy(pq);
    graph_destroy(g);
    return 0;
}