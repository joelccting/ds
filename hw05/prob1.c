#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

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

#define BUFSZ (128)
typedef long long LL;

/* edge e goes from vertex u to vertex v with weight w */
typedef struct graph Graph;
struct graph
{
    int *head;  // head[u] = e
    int *to;    // to[e] = v
    LL *weight; // weight[e] = w
    int *next;  // next[e] =
};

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

typedef struct node Node;
struct node
{
    LL dist;
    int edges;
    int u;
};

typedef struct priority_queue PriorityQueue;
struct priority_queue
{
    int size;
    int capacity;
    Node *data;
};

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

int is_better(Node *a, Node *b)
{
    return ((a->dist < b->dist) || (a->dist == b->dist && a->edges < b->edges));
}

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
        return;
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

/**
 * @brief Parse query input
 * @param[in] buf Pointer to buffer
 * @param[out] start Pointer to start location
 * @param[out] via Pointer to via location
 * @param[out] dest Pointer to destination location
 * @return 1 for mode 1: regular navigation; 2 for mode 2: navigation via a required location; otherwise for failure.
 */
int parse_query(char *buf, int *start, int *via, int *dest)
{
    int retval = 0;
    int params[4], idx = 0;

    if (!buf || !start || !dest)
    {
        err(("Null pointer\n"));
        return retval;
    }

    char *pch = strtok(buf, " \r\n");
    while (pch)
    {
        params[idx] = atoi(pch);
        idx++;
        pch = strtok(NULL, " \r\n");
    }

    retval = params[0];
    if (1 == retval)
    {
        *start = params[1];
        *dest = params[2];
    }
    else if (2 == retval)
    {
        *start = params[1];
        if (via)
            *via = params[2];
        *dest = params[3];
    }

    return retval;
}

int main()
{
    int N,     // number of locations on campus
        M,     // number of roads
        fromv, // from-location
        tov,   // to-location
        distance,
        Q, // number of queries
        mode, start, via, dest;
    char buf[BUFSZ];

    /* Get the number of locations on campus */
    if (1 != scanf("%d ", &N))
    {
        err(("Wrong input\n"));
        return 0;
    }

    /* Get the number of roads */
    if (1 != scanf("%d ", &M))
    {
        err(("Wrong input\n"));
        return 0;
    }

    Graph *g = graph_create(N, M);

    /* Get triplet of roads: from-location, to-location, distance */
    int idx = 0;
    for (int i = 0; i < M; ++i)
    {
        if (3 != scanf("%d%d%d ", &fromv, &tov, &distance))
        {
            err(("Wrong input\n"));
            return 0;
        }

        graph_add_edge(g, fromv, tov, distance, idx++);
        graph_add_edge(g, tov, fromv, distance, idx++);
    }

    /* Get the number of queries */
    if (1 != scanf("%d ", &Q))
    {
        err(("Wrong input\n"));
        return 0;
    }

    /* Respond to queries */
    for (int i = 0; i < Q; ++i)
    {
        if (fgets(buf, BUFSZ - 1, stdin))
        {
            mode = parse_query(buf, &start, &via, &dest);
            if (1 == mode)
                dbg(("mode=%d start=%d dest=%d\n", mode, start, dest));
            else if (2 == mode)
                dbg(("mode=%d start=%d via=%d dest=%d\n", mode, start, via, dest));
        }
    }

    graph_destroy(g);
    return 0;
}