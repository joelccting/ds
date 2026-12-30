#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 55
#define MAX_R 15
#define MAX_EFF_LEN 256

typedef struct
{
    char type; /* 'N' (normal), 'L', 'S', 'H', 'P', 'B', 'T' */
    int value;
} Cell;

typedef struct
{
    int roll;
    int from;
    int move_to;
    int final_pos;
    int score;
    int bonus;
    int penalty;
    int shield;
    char effect[MAX_EFF_LEN];
} TurnRecord;

typedef struct
{
    int pos;
    int score;
    int bonus;
    int penalty;
    int shield;
    unsigned char collected[MAX_N];
} PlayerState;

static int N, K, R, C, G;
static Cell board[MAX_N];
static TurnRecord turns[MAX_R];

static int total_routes = 0;
static int shortest_route_id = -1;
static int shortest_turns = 1000000;
static int highest_route_id = -1;
static int highest_score = -1;

static void append_effect(char *buf, const char *part)
{
    size_t len = strlen(buf);
    if (len > 0)
    {
        strncat(buf, ";", MAX_EFF_LEN - len - 1);
        len = strlen(buf);
    }
    strncat(buf, part, MAX_EFF_LEN - len - 1);
}

static void print_route(int route_id, int num_turns, int final_score)
{
    /* Print one blank line after the previous route's result line */
    if (route_id > 1)
    {
        printf("\n\n");
    }

    printf("Route %d:\n", route_id);
    printf("Dice:");
    for (int i = 0; i < num_turns; i++)
    {
        printf(" %d", turns[i].roll);
    }
    putchar('\n');

    for (int i = 0; i < num_turns; i++)
    {
        const TurnRecord *tr = &turns[i];
        printf("Turn %d: roll=%d, from=%d, move_to=%d, effect=%s, final=%d, score=%d, bonus=%d, penalty=%d, shield=%d\n",
               i + 1, tr->roll, tr->from, tr->move_to, tr->effect,
               tr->final_pos, tr->score, tr->bonus, tr->penalty, tr->shield);
    }

    printf("Result: Win in %d turns, score=%d", num_turns, final_score);
}

static void dfs(int depth, const PlayerState *st)
{
    if (depth >= R)
        return;

    for (int roll = 1; roll <= K; roll++)
    {
        PlayerState next = *st;
        TurnRecord *tr = &turns[depth];

        int eff_move = roll + next.bonus - next.penalty;
        /* Consume pending bonus and penalty immediately */
        next.bonus = 0;
        next.penalty = 0;

        tr->roll = roll;
        tr->from = st->pos;
        tr->effect[0] = '\0';

        if (eff_move <= 0)
        {
            /* Stay in place; do not re-trigger the current cell's effect */
            next.pos = st->pos;
            tr->move_to = st->pos;
            append_effect(tr->effect, "None");
        }
        else
        {
            int raw_pos = st->pos + eff_move;
            tr->move_to = raw_pos;

            if (raw_pos >= N)
            {
                /* Reached or passed goal: end immediately without cell effects */
                next.pos = N;
                append_effect(tr->effect, "Reach goal");
            }
            else
            {
                next.pos = raw_pos;

                /* Process chained special cell effects in order of arrival */
                while (1)
                {
                    const Cell *cell = &board[next.pos];
                    char part[64];

                    if (cell->type == 'L')
                    {
                        int dst = cell->value;
                        snprintf(part, sizeof(part), "Ladder %d->%d", next.pos, dst);
                        append_effect(tr->effect, part);
                        next.pos = dst;
                        continue;
                    }
                    else if (cell->type == 'S')
                    {
                        if (next.shield)
                        {
                            next.shield = 0;
                            append_effect(tr->effect, "Snake blocked");
                        }
                        else
                        {
                            int dst = cell->value;
                            snprintf(part, sizeof(part), "Snake %d->%d", next.pos, dst);
                            append_effect(tr->effect, part);
                            next.pos = dst;
                            continue;
                        }
                    }
                    else if (cell->type == 'H')
                    {
                        next.shield = 1;
                        append_effect(tr->effect, "Shield");
                    }
                    else if (cell->type == 'P')
                    {
                        next.penalty = cell->value;
                        snprintf(part, sizeof(part), "Penalty -%d", cell->value);
                        append_effect(tr->effect, part);
                    }
                    else if (cell->type == 'B')
                    {
                        next.bonus = cell->value;
                        snprintf(part, sizeof(part), "Bonus +%d", cell->value);
                        append_effect(tr->effect, part);
                    }
                    else if (cell->type == 'T')
                    {
                        if (!next.collected[next.pos])
                        {
                            next.collected[next.pos] = 1;
                            next.score += cell->value;
                            snprintf(part, sizeof(part), "Treasure +%d", cell->value);
                            append_effect(tr->effect, part);
                        }
                    }
                    break;
                }

                if (tr->effect[0] == '\0')
                {
                    append_effect(tr->effect, "None");
                }
            }
        }

        tr->final_pos = next.pos;
        tr->score = next.score;
        tr->bonus = next.bonus;
        tr->penalty = next.penalty;
        tr->shield = next.shield;

        if (next.pos == N)
        {
            if (next.score >= G)
            {
                int num_turns = depth + 1;
                total_routes++;
                if (num_turns < shortest_turns)
                {
                    shortest_turns = num_turns;
                    shortest_route_id = total_routes;
                }
                if (next.score > highest_score)
                {
                    highest_score = next.score;
                    highest_route_id = total_routes;
                }
                print_route(total_routes, num_turns, next.score);
            }
            /* Route ends immediately upon reaching goal */
            continue;
        }

        dfs(depth + 1, &next);
    }
}

int main(void)
{
    if (scanf("%d %d %d %d %d", &N, &K, &R, &C, &G) != 5)
        return 0;

    for (int i = 1; i <= N; i++)
    {
        board[i].type = 'N';
        board[i].value = 0;
    }

    for (int i = 0; i < C; i++)
    {
        int idx, val;
        char type;
        scanf("%d %c %d", &idx, &type, &val);
        board[idx].type = type;
        board[idx].value = val;
    }

    PlayerState init;
    memset(&init, 0, sizeof(init));
    init.pos = 1;

    dfs(0, &init);

    if (total_routes == 0)
    {
        printf("No successful route");
    }
    else
    {
        printf("\n\nSummary:\n");
        printf("Total successful routes: %d\n", total_routes);
        printf("Shortest route: Route %d, turns=%d\n", shortest_route_id, shortest_turns);
        printf("Highest score: Route %d, score=%d", highest_route_id, highest_score);
    }

    return 0;
}