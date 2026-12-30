#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node
{
    int id;
    int pinned;
    struct Node *next;
} Node;

static Node *head = NULL;
static Node *last_pinned = NULL;

static void add_node(int id)
{
    Node *n = (Node *)malloc(sizeof(Node));
    n->id = id;
    n->pinned = 0;
    n->next = NULL;
    if (head == NULL)
    {
        head = n;
        return;
    }
    Node *cur = head;
    while (cur->next != NULL)
    {
        cur = cur->next;
    }
    cur->next = n;
}

static void find_node(int id, Node **out_cur, Node **out_prev)
{
    Node *prev = NULL;
    Node *cur = head;
    while (cur != NULL && cur->id != id)
    {
        prev = cur;
        cur = cur->next;
    }
    *out_cur = cur;
    *out_prev = prev;
}

static void pin_node(int id)
{
    Node *cur, *prev;
    find_node(id, &cur, &prev);
    if (cur == NULL || cur->pinned)
        return;

    if (last_pinned == NULL)
    {
        if (cur != head)
        {
            prev->next = cur->next;
            head = cur;
            cur->next = head;
        }
        cur->pinned = 1;
        last_pinned = cur;
    }
    else
    {
        prev->next = cur->next;
        cur->next = last_pinned->next;
        last_pinned->next = cur;
        cur->pinned = 1;
    }
}

static void unpin_node(int id)
{
    Node *cur, *prev;
    find_node(id, &cur, &prev);
    if (cur == NULL || !cur->pinned)
        return;

    cur->pinned = 0;
    if (cur == last_pinned)
    {
        return;
    }

    if (cur == head)
    {
        head = cur->next;
    }
    else
    {
        prev->next = cur->next;
    }
    cur->next = last_pinned->next;
    last_pinned->next = cur;
}

static void print_list(void)
{
    Node *cur = head;
    while (cur != NULL)
    {
        printf("%d", cur->id);
        if (cur->next != NULL)
            putchar(' ');
        cur = cur->next;
    }
    putchar('\n');
}

int main(void)
{
    char op[16];
    int id;
    while (scanf("%15s", op) == 1)
    {
        if (strcmp(op, "ADD") == 0)
        {
            scanf("%d", &id);
            add_node(id);
        }
        else if (strcmp(op, "PIN") == 0)
        {
            scanf("%d", &id);
            pin_node(id);
        }
        else if (strcmp(op, "UNPIN") == 0)
        {
            scanf("%d", &id);
            unpin_node(id);
        }
        else if (strcmp(op, "PRINT") == 0)
        {
            print_list();
        }
    }
    return 0;
}