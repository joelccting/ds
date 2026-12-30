#include <stdio.h>
#include <stdlib.h>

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

static Node *reverse_list(Node *head)
{
    Node *prev = NULL;
    Node *cur = head;
    while (cur != NULL)
    {
        Node *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

/* Stage 1: Move all even nodes before odd nodes, preserving relative order */
static Node *partition_even_odd(Node *head)
{
    Node *even_head = NULL, *even_tail = NULL;
    Node *odd_head = NULL, *odd_tail = NULL;
    Node *cur = head;

    while (cur != NULL)
    {
        if (cur->val % 2 == 0)
        {
            if (even_head == NULL)
            {
                even_head = even_tail = cur;
            }
            else
            {
                even_tail->next = cur;
                even_tail = cur;
            }
        }
        else
        {
            if (odd_head == NULL)
            {
                odd_head = odd_tail = cur;
            }
            else
            {
                odd_tail->next = cur;
                odd_tail = cur;
            }
        }
        cur = cur->next;
    }

    if (even_head == NULL)
        return odd_head;
    even_tail->next = odd_head;
    return even_head;
}

/* Stage 2: Split in half (first half gets the extra node if odd N) and reverse second half */
static Node *split_and_reverse_second(Node *head)
{
    if (head == NULL || head->next == NULL)
        return NULL;
    Node *slow = head;
    Node *fast = head->next;
    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }
    Node *second = slow->next;
    return reverse_list(second);
}

/* Stage 3: Interleave first half (a) and reversed second half (b) */
static Node *interleave(Node *a, Node *b)
{
    Node *head = a;
    while (a != NULL && b != NULL)
    {
        Node *next_b = b->next;
        a->next = b;
        b->next = a->next;
        a = b->next;
        b = next_b;
    }
    return head;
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
    if (scanf("%d", &n) != 1 || n <= 0)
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

    head = partition_even_odd(head);
    Node *second = split_and_reverse_second(head);
    head = interleave(head, second);
    print_list(head);
    return 0;
}