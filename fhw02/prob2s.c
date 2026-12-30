#include <stdio.h>
#include <stdlib.h>

#define MAX_M 105
#define MAX_N 5005
#define INF 1000000000

typedef struct
{
    int id;
    // int arrival_time;
    long long arrival_time;
    int pages;
} Job;

typedef struct
{
    int job_id;
    int rem_pages;
} QItem;

typedef struct
{
    QItem data[MAX_N * 2];
    int head, tail;
} Queue;

static void q_init(Queue *q) { q->head = q->tail = 0; }
static int q_empty(const Queue *q) { return q->head == q->tail; }
static void q_push(Queue *q, int job_id, int rem_pages)
{
    q->data[q->tail].job_id = job_id;
    q->data[q->tail].rem_pages = rem_pages;
    q->tail++;
}
static QItem q_pop(Queue *q) { return q->data[q->head++]; }

typedef struct
{
    int id;
    int speed;
    int heat_limit;
    int rest_time;
    int consec;
    int resting;
    int rest_end;
    int busy;
    int cur_job_id;
    int cur_rem;
    int next_page_time;
    Queue q;
} Printer;

static int M, N;
static Printer printers[MAX_M];
static Job jobs[MAX_N];

static int cmp_job(const void *a, const void *b)
{
    const Job *ja = (const Job *)a;
    const Job *jb = (const Job *)b;
    if (ja->arrival_time != jb->arrival_time)
        return (ja->arrival_time > jb->arrival_time) - (ja->arrival_time < jb->arrival_time);
    return ja->id - jb->id;
}

static int estimate_finish(const Printer *p, int now, int pages)
{
    int t = p->resting ? p->rest_end : now;
    int total_pages = pages;
    if (p->busy)
    {
        t = p->next_page_time;
        total_pages += p->cur_rem - 1;
    }
    for (int i = p->q.head; i < p->q.tail; i++)
    {
        total_pages += p->q.data[i].rem_pages;
    }
    return t + total_pages * p->speed;
}

static int choose_printer(int now, int pages, int exclude_id)
{
    int best_id = -1;
    int best_time = 0;
    for (int i = 1; i <= M; i++)
    {
        if (i == exclude_id)
            continue;
        int ft = estimate_finish(&printers[i], now, pages);
        if (best_id == -1 || ft < best_time)
        {
            best_id = i;
            best_time = ft;
        }
    }
    return best_id;
}

int main(void)
{
    if (scanf("%d %d", &M, &N) != 2)
        return 0;
    for (int i = 1; i <= M; i++)
    {
        printers[i].id = i;
        scanf("%d %d %d", &printers[i].speed, &printers[i].heat_limit, &printers[i].rest_time);
        printers[i].consec = 0;
        printers[i].resting = 0;
        printers[i].busy = 0;
        q_init(&printers[i].q);
    }
    for (int i = 1; i <= N; i++)
    {
        jobs[i].id = i;
        scanf("%d %d", &jobs[i].arrival_time, &jobs[i].pages);
    }
    qsort(jobs + 1, N, sizeof(Job), cmp_job);

    int next_job = 1;
    int completed = 0;
    int cur_time = 0;
    int reassign_job[MAX_M];
    int reassign_rem[MAX_M];

    while (completed < N)
    {
        int next_t = INF;
        if (next_job <= N && jobs[next_job].arrival_time < next_t)
        {
            next_t = jobs[next_job].arrival_time;
        }
        for (int i = 1; i <= M; i++)
        {
            if (printers[i].busy && printers[i].next_page_time < next_t)
            {
                next_t = printers[i].next_page_time;
            }
            if (printers[i].resting && printers[i].rest_end < next_t)
            {
                next_t = printers[i].rest_end;
            }
        }
        cur_time = next_t;

        int overheat_flag[MAX_M] = {0};

        // (1) COMPLETE
        for (int i = 1; i <= M; i++)
        {
            Printer *p = &printers[i];
            if (p->busy && p->next_page_time == cur_time)
            {
                p->cur_rem--;
                p->consec++;
                if (p->cur_rem == 0)
                {
                    printf("Time %d: COMPLETE Job %d in Printer %d\n", cur_time, p->cur_job_id, i);
                    p->busy = 0;
                    completed++;
                    if (p->consec >= p->heat_limit)
                    {
                        overheat_flag[i] = 1;
                        reassign_job[i] = p->cur_job_id;
                        reassign_rem[i] = p->cur_rem;
                    }
                }
                else if (p->consec >= p->heat_limit)
                {
                    overheat_flag[i] = 1;
                    reassign_job[i] = p->cur_job_id;
                    reassign_rem[i] = p->cur_rem;
                    p->busy = 0;
                }
                else
                {
                    p->next_page_time = cur_time + p->speed;
                }
            }
        }
        if (completed == N)
            break;

        // (2) OVERHEAT
        for (int i = 1; i <= M; i++)
        {
            if (overheat_flag[i])
            {
                Printer *p = &printers[i];
                p->resting = 1;
                p->rest_end = cur_time + p->rest_time;
                p->consec = 0;
                printf("Time %d: OVERHEAT Printer %d, Restart time=%d\n", cur_time, i, p->rest_end);
            }
        }

        // (3) REST END
        for (int i = 1; i <= M; i++)
        {
            Printer *p = &printers[i];
            if (p->resting && p->rest_end == cur_time)
            {
                p->resting = 0;
                printf("Time %d: REST END Printer %d\n", cur_time, i);
            }
        }

        // (4) ARRIVE
        int arr_start = next_job;
        while (next_job <= N && jobs[next_job].arrival_time == cur_time)
        {
            printf("Time %d: ARRIVE Job %d, pages=%d\n", cur_time, jobs[next_job].id, jobs[next_job].pages);
            next_job++;
        }

        // (5) REASSIGN
        for (int i = 1; i <= M; i++)
        {
            // if (overheat_flag[i])
            if (overheat_flag[i] && reassign_rem[i] > 0)
            {
                int dst = choose_printer(cur_time, reassign_rem[i], i);
                q_push(&printers[dst].q, reassign_job[i], reassign_rem[i]);
                printf("Time %d: REASSIGN Job %d, remaining pages=%d, from Printer %d to Printer %d\n",
                       cur_time, reassign_job[i], reassign_rem[i], i, dst);
            }
        }

        // (6) ASSIGN
        for (int k = arr_start; k < next_job; k++)
        {
            int dst = choose_printer(cur_time, jobs[k].pages, -1);
            q_push(&printers[dst].q, jobs[k].id, jobs[k].pages);
            printf("Time %d: ASSIGN Job %d to Printer %d\n", cur_time, jobs[k].id, dst);
        }

        // (7) START
        for (int i = 1; i <= M; i++)
        {
            Printer *p = &printers[i];
            if (!p->busy && !p->resting && !q_empty(&p->q))
            {
                QItem item = q_pop(&p->q);
                p->busy = 1;
                p->cur_job_id = item.job_id;
                p->cur_rem = item.rem_pages;
                p->next_page_time = cur_time + p->speed;
                printf("Time %d: START Printer %d, Job %d, remaining pages=%d\n",
                       cur_time, i, p->cur_job_id, p->cur_rem);
            }
            else if (!p->busy && !p->resting)
            {
                p->consec = 0;
            }
        }
    }

    printf("Finish time: %d", cur_time);
    return 0;
}