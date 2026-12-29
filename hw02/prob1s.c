#include <stdio.h>
#include <string.h>

#define MAX_HW 165
#define MAX_M 55

#define ACTIVE 0
#define WIN 1
#define DIE 2
#define NO_PATH 3

typedef struct
{
    int r, c;
} Pos;

typedef struct
{
    int id;
    int hp;
    int wins;
    int state;
    Pos stack[MAX_HW * MAX_HW];
    int top;
    unsigned char visited[MAX_HW][MAX_HW];
} Robot;

static int H, W, M;
static char grid[MAX_HW][MAX_HW];
static int occ[MAX_HW][MAX_HW];
static Robot robots[MAX_M];

static const int dr[4] = {-1, 0, 1, 0};
static const int dc[4] = {0, -1, 0, 1};

static void apply_win(Robot *w)
{
    w->hp -= ++w->wins;
    if (w->hp <= 0)
    {
        w->state = DIE;
        occ[w->stack[w->top].r][w->stack[w->top].c] = 0;
    }
}

static int in_bounds(int r, int c)
{
    return r >= 1 && r <= H && c >= 1 && c <= W;
}

static void step_robot(Robot *mover)
{
    int old_r = mover->stack[mover->top].r;
    int old_c = mover->stack[mover->top].c;

    int nr = -1, nc = -1;
    int exploring = 0;
    for (int d = 0; d < 4; d++)
    {
        int tr = old_r + dr[d];
        int tc = old_c + dc[d];
        if (in_bounds(tr, tc) && grid[tr][tc] != '#' && !mover->visited[tr][tc])
        {
            nr = tr;
            nc = tc;
            exploring = 1;
            break;
        }
    }

    if (exploring)
    {
        mover->top++;
        mover->stack[mover->top].r = nr;
        mover->stack[mover->top].c = nc;
        mover->visited[nr][nc] = 1;
    }
    else
    {
        if (mover->top == 0)
        {
            mover->state = NO_PATH;
            occ[old_r][old_c] = 0;
            return;
        }
        mover->top--;
        nr = mover->stack[mover->top].r;
        nc = mover->stack[mover->top].c;
    }

    if (grid[nr][nc] == 'E')
    {
        mover->state = WIN; occ[old_r][old_c] = 0;
        return;
    }

    if (occ[nr][nc] != 0)
    {
        occ[old_r][old_c] = 0;
        Robot *def = &robots[occ[nr][nc]];
        if (mover->hp > def->hp)
        {
            def->state = DIE;
            occ[nr][nc] = mover->id;
            apply_win(mover);
        }
        else if (def->hp > mover->hp)
        {
            mover->state = DIE;
            apply_win(def);
        }
        else
        {
            mover->state = DIE;
            def->state = DIE;
            occ[nr][nc] = 0;
        }
    }
    else
    {
        occ[old_r][old_c] = 0;
        occ[nr][nc] = mover->id;
    }
}

int main(void)
{
    if (scanf("%d %d %d", &H, &W, &M) != 3)
        return 0;
    for (int r = 1; r <= H; r++)
    {
        scanf("%s", grid[r] + 1);
    }

    for (int i = 1; i <= M; i++)
    {
        int sr, sc, hp;
        scanf("%d %d %d", &sr, &sc, &hp);
        robots[i].id = i;
        robots[i].hp = hp;
        robots[i].wins = 0;
        robots[i].state = ACTIVE;
        robots[i].top = 0;
        robots[i].stack[0].r = sr;
        robots[i].stack[0].c = sc;
        robots[i].visited[sr][sc] = 1;
        occ[sr][sc] = i;
    }

    int active = M;
    while (active > 0)
    {
        active = 0;
        for (int i = 1; i <= M; i++)
        {
            if (robots[i].state == ACTIVE)
            {
                step_robot(&robots[i]);
                if (robots[i].state == ACTIVE)
                {
                    active++;
                }
            }
        }
    }

    for (int i = 1; i <= M; i++)
    {
        if (robots[i].state == WIN)
        {
            printf("Robot %d: WIN\nPath: ", i);
            for (int k = 0; k <= robots[i].top; k++)
            {
                if (k > 0)
                    printf("->");
                printf("(%d,%d)", robots[i].stack[k].r, robots[i].stack[k].c);
            }
        }
        else if (robots[i].state == DIE)
        {
            printf("Robot %d: DIE\nPath: ", i);
            for (int k = 0; k <= robots[i].top; k++)
            {
                if (k > 0)
                    printf("->");
                printf("(%d,%d)", robots[i].stack[k].r, robots[i].stack[k].c);
            }
        }
        else
        {
            printf("Robot %d: NO PATH", i);
        }
        if (i < M)
            putchar('\n');
    }
    return 0;
}