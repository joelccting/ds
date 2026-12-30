#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node
{
    int id;
    int pinned;
    struct Node *next;
} Node;

static Node *make_node(int id)
{
    Node *n = (Node *)malloc(sizeof(Node));
    n->id = id;
    n->pinned = 0;
    n->next = NULL;
    return n;
}

/* Return the predecessor of the node at 0-based position pos */
static Node *find_prev(Node *dummy, int pos)
{
    Node *prev = dummy;
    for (int i = 0; i < pos && prev->next != NULL; i++)
    {
        prev = prev->next;
    }
    return prev;
}

/* Return the last node in the list (or dummy if the list is empty) */
static Node *find_tail(Node *dummy)
{
    Node *cur = dummy;
    while (cur->next != NULL)
    {
        cur = cur->next;
    }
    return cur;
}

/* ADD id: append a new unpinned post to the end of the profile */
static void op_add(Node *dummy, int id)
{
    Node *tail = find_tail(dummy);
    tail->next = make_node(id);
}

/* DELETE x: remove the post at position x */
static void op_delete(Node *dummy, int x)
{
    Node *prev = find_prev(dummy, x);
    Node *target = prev->next;
    if (target == NULL)
        return;
    prev->next = target->next;
    free(target);
}

/* PIN x: pin the post at position x and place it after the last pinned post */
static void op_pin(Node *dummy, int x)
{
    Node *prev = find_prev(dummy, x);
    Node *target = prev->next;
    if (target == NULL || target->pinned)
        return;

    /* Detach target from its current position */
    prev->next = target->next;

    /* Find the end of the contiguous pinned region */
    Node *last_pinned = dummy;
    while (last_pinned->next != NULL && last_pinned->next->pinned)
    {
        last_pinned = last_pinned->next;
    }

    target->pinned = 1;
    target->next = last_pinned->next;
    last_pinned->next = target;
}

/* UNPIN x: unpin the post at position x and move it to the end of the profile */
static void op_unpin(Node *dummy, int x)
{
    Node *prev = find_prev(dummy, x);
    Node *target = prev->next;
    if (target == NULL || !target->pinned)
        return;

    /* Detach target and append to the tail */
    prev->next = target->next;
    target->pinned = 0;
    target->next = NULL;

    Node *tail = find_tail(dummy);
    tail->next = target;
}

/* MOVE x AFTER y: move the post at position x immediately after position y */
static void op_move(Node *dummy, int x, int y)
{
    if (x == y)
        return;

    Node *prev_x = find_prev(dummy, x);
    Node *node_x = prev_x->next;
    Node *prev_y = find_prev(dummy, y);
    Node *node_y = prev_y->next;
    if (node_x == NULL || node_y == NULL)
        return;

    /* Already immediately after node_y */
    if (node_y->next == node_x)
        return;

    /* Detach node_x and insert it right after node_y */
    prev_x->next = node_x->next;
    node_x->next = node_y->next;
    node_y->next = node_x;
}

static void print_list(const Node *dummy)
{
    const Node *cur = dummy->next;
    while (cur != NULL)
    {
        printf("%d", cur->id);
        if (cur->next != NULL)
            putchar(' ');
        cur = cur->next;
    }
    putchar('\n');
}

static void free_list(Node *dummy)
{
    Node *cur = dummy->next;
    while (cur != NULL)
    {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    dummy->next = NULL;
}

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    Node dummy = {0, 0, NULL};
    Node *tail = &dummy;

    for (int i = 0; i < n; i++)
    {
        int id;
        scanf("%d", &id);
        tail->next = make_node(id);
        tail = tail->next;
    }

    int m;
    if (scanf("%d", &m) != 1)
    {
        free_list(&dummy);
        return 0;
    }

    char cmd[16];
    for (int i = 0; i < m; i++)
    {
        scanf("%15s", cmd);
        if (strcmp(cmd, "ADD") == 0)
        {
            int id;
            scanf("%d", &id);
            op_add(&dummy, id);
        }
        else if (strcmp(cmd, "DELETE") == 0)
        {
            int x;
            scanf("%d", &x);
            op_delete(&dummy, x);
        }
        else if (strcmp(cmd, "PIN") == 0)
        {
            int x;
            scanf("%d", &x);
            op_pin(&dummy, x);
        }
        else if (strcmp(cmd, "UNPIN") == 0)
        {
            int x;
            scanf("%d", &x);
            op_unpin(&dummy, x);
        }
        else if (strcmp(cmd, "MOVE") == 0)
        {
            int x, y;
            char after_kw[16];
            scanf("%d %15s %d", &x, after_kw, &y);
            op_move(&dummy, x, y);
        }
    }

    print_list(&dummy);
    free_list(&dummy);
    return 0;
}