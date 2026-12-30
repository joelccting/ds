#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node
{
    int val;
    struct Node *next;
} Node;

static Node *make_node(int val)
{
    Node *n = (Node *)malloc(sizeof(Node));
    n->val = val;
    n->next = NULL;
    return n;
}

static Node *insert_at(Node *head, int p, int x)
{
    Node *n = make_node(x);
    if (p == 0 || head == NULL)
    {
        n->next = head;
        return n;
    }
    Node *cur = head;
    Node *pre;
    // for (int i = 0; i < p && cur->next != NULL; i++)
    for (int i = 0; i < p && cur != NULL; i++)
    {
        pre = cur;
        cur = cur->next;
    }
    // n->next = cur->next;
    // cur->next = n;

    n->next = cur;
    pre->next = n;
    return head;
}

static Node *delete_at(Node *head, int p)
{
    if (head == NULL)
        return NULL;
    if (p == 0)
    {
        Node *next = head->next;
        free(head);
        return next;
    }
    Node *cur = head;
    for (int i = 0; i < p - 1 && cur->next != NULL; i++)
    {
        cur = cur->next;
    }
    if (cur->next != NULL)
    {
        Node *target = cur->next;
        cur->next = target->next;
        free(target);
    }
    return head;
}

static Node *swap_segments(Node *head, int l1, int r1, int l2, int r2)
{
    Node dummy;
    dummy.next = head;

    Node *prev1 = &dummy;
    for (int i = 0; i < l1; i++)
        prev1 = prev1->next;
    Node *head1 = prev1->next;

    Node *tail1 = head1;
    for (int i = l1; i < r1; i++)
        tail1 = tail1->next;
    Node *after1 = tail1->next;

    Node *prev2 = tail1;
    for (int i = r1 + 1; i < l2; i++)
        prev2 = prev2->next;
    Node *head2 = prev2->next;

    Node *tail2 = head2;
    for (int i = l2; i < r2; i++)
        tail2 = tail2->next;
    Node *after2 = tail2->next;

    if (r1 + 1 != l2)
    {
        prev1->next = head2;
        tail2->next = after1;
        prev2->next = head1;
        tail1->next = after2;
    }
    else
    {
        prev1->next = head2;
        tail2->next = head1;
        tail1->next = after2;
    }

    return dummy.next;
}

static Node *reverse_list(Node *head)
{
    Node *prev = NULL, *cur = head;
    while (cur != NULL)
    {
        Node *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

static Node *fold_group(Node *head, int len, Node **out_tail)
{
    if (len <= 1)
    {
        *out_tail = head;
        if (head)
            head->next = NULL;
        return head;
    }

    int first_len = (len + 1) / 2;
    Node *mid = head;
    for (int i = 1; i < first_len; i++)
    {
        mid = mid->next;
    }
    Node *second = reverse_list(mid->next);
    mid->next = NULL;

    Node *a = head, *b = second;
    Node *tail = NULL;
    while (a != NULL && b != NULL)
    {
        Node *na = a->next;
        Node *nb = b->next;
        a->next = b;
        b->next = na;
        tail = (na != NULL) ? na : b;
        a = na;
        b = nb;
    }
    *out_tail = tail;
    return head;
}

static Node *fold_all(Node *head, int *groups, int k)
{
    Node dummy;
    dummy.next = NULL;
    Node *res_tail = &dummy;
    Node *cur = head;

    for (int gi = 0; gi < k && cur != NULL; gi++)
    {
        int g = groups[gi];
        int count = 0;
        Node *scan = cur;
        Node *prev_scan = NULL;
        while (scan != NULL && count < g)
        {
            prev_scan = scan;
            scan = scan->next;
            count++;
        }
        // if (count < g)
        // {
        //     break;
        // }
        Node *next_group = scan;
        prev_scan->next = NULL;

        Node *folded_tail = NULL;
        Node *folded_head = fold_group(cur, count, &folded_tail);
        res_tail->next = folded_head;
        res_tail = folded_tail;
        cur = next_group;
    }

    res_tail->next = cur;
    return dummy.next;
}

static void print_list(Node *head)
{
    for (Node *cur = head; cur != NULL; cur = cur->next)
    {
        printf("%d", cur->val);
        if (cur->next != NULL)
            putchar(' ');
    }
    putchar('\n');
}

int main(void)
{
    int n, x;
    if (scanf("%d", &n) != 1)
        return 0;

    Node *head = NULL, *tail = NULL;
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &x);
        Node *node = make_node(x);
        if (head == NULL)
            head = tail = node;
        else
        {
            tail->next = node;
            tail = node;
        }
    }

    int m;
    scanf("%d", &m);
    char op[16];
    for (int i = 0; i < m; i++)
    {
        scanf("%15s", op);
        if (strcmp(op, "INSERT") == 0)
        {
            int p, val;
            scanf("%d %d", &p, &val);
            head = insert_at(head, p, val);
        }
        else if (strcmp(op, "DELETE") == 0)
        {
            int p;
            scanf("%d", &p);
            head = delete_at(head, p);
        }
        else if (strcmp(op, "SWAP") == 0)
        {
            int l1, r1, l2, r2;
            scanf("%d %d %d %d", &l1, &r1, &l2, &r2);
            head = swap_segments(head, l1, r1, l2, r2);
        }
    }

    int k;
    scanf("%d", &k);
    int *groups = (int *)malloc(sizeof(int) * k);
    for (int i = 0; i < k; i++)
    {
        scanf("%d", &groups[i]);
    }

    head = fold_all(head, groups, k);
    print_list(head);
    free(groups);
    return 0;
}