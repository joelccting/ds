#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 95
#define MAX_CODE 135
#define MAX_NODES 200

typedef struct Node
{
    unsigned char ch;
    unsigned char min_char;
    int freq;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct
{
    Node *data[MAX_NODES];
    int size;
} MinHeap;

static Node node_pool[MAX_NODES];
static int pool_idx = 0;

static unsigned char parse_char(const char *tok)
{
    if (strcmp(tok, "<space>") == 0)
    {
        return (unsigned char)32;
    }
    return (unsigned char)tok[0];
}

static int node_less(const Node *a, const Node *b)
{
    if (a->freq != b->freq)
    {
        return a->freq < b->freq;
    }
    return a->min_char < b->min_char;
}

static void heap_push(MinHeap *h, Node *n)
{
    int i = h->size++;
    h->data[i] = n;
    while (i > 0)
    {
        int p = (i - 1) / 2;
        if (node_less(h->data[i], h->data[p]))
        {
            Node *tmp = h->data[i];
            h->data[i] = h->data[p];
            h->data[p] = tmp;
            i = p;
        }
        else
        {
            break;
        }
    }
}

static Node *heap_pop(MinHeap *h)
{
    Node *top = h->data[0];
    h->data[0] = h->data[--h->size];
    int i = 0;
    while (1)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int best = i;
        if (left < h->size && node_less(h->data[left], h->data[best]))
        {
            best = left;
        }
        if (right < h->size && node_less(h->data[right], h->data[best]))
        {
            best = right;
        }
        if (best == i)
        {
            break;
        }
        Node *tmp = h->data[i];
        h->data[i] = h->data[best];
        h->data[best] = tmp;
        i = best;
    }
    return top;
}

static Node *make_node(unsigned char ch, int freq, Node *left, Node *right)
{
    Node *n = &node_pool[pool_idx++];
    n->ch = ch;
    n->freq = freq;
    n->left = left;
    n->right = right;
    if (left == NULL && right == NULL)
    {
        n->min_char = ch;
    }
    else
    {
        n->min_char = (left->min_char < right->min_char) ? left->min_char : right->min_char;
    }
    return n;
}

static void build_codes(Node *root, char *buf, int depth, char codes[MAX_CHARS][MAX_CODE])
{
    if (root == NULL)
        return;
    if (root->left == NULL && root->right == NULL)
    {
        if (depth == 0)
        {
            buf[0] = '0';
            buf[1] = '\0';
        }
        else
        {
            buf[depth] = '\0';
        }
        strcpy(codes[root->ch - 32], buf);
        return;
    }
    buf[depth] = '0';
    build_codes(root->left, buf, depth + 1, codes);
    buf[depth] = '1';
    build_codes(root->right, buf, depth + 1, codes);
}

int main(void)
{
    int T;
    if (scanf("%d", &T) != 1)
        return 0;

    while (T--)
    {
        int n;
        scanf("%d", &n);

        MinHeap heap;
        heap.size = 0;
        unsigned char order[MAX_CHARS];
        char tok[16];

        pool_idx = 0;

        for (int i = 0; i < n; i++)
        {
            int f;
            scanf("%15s %d", tok, &f);
            unsigned char ch = parse_char(tok);
            order[i] = ch;
            heap_push(&heap, make_node(ch, f, NULL, NULL));
        }

        while (heap.size > 1)
        {
            Node *a = heap_pop(&heap);
            Node *b = heap_pop(&heap);
            heap_push(&heap, make_node(0, a->freq + b->freq, a, b));
        }

        Node *root = heap.data[0];
        char codes[MAX_CHARS][MAX_CODE];
        memset(codes, 0, sizeof(codes));
        char buf[MAX_CODE];
        build_codes(root, buf, 0, codes);

        int ok = 1;
        char sub_code[MAX_CODE];
        for (int i = 0; i < n; i++)
        {
            scanf("%15s %134s", tok, sub_code);
            // int idx = order[i] - 32;
            int idx = parse_char(tok) - 32;
            if (strcmp(codes[idx], sub_code) != 0)
            {
                ok = 0;
            }
        }

        printf("%s\n", ok ? "YES" : "NO");
    }
    return 0;
}