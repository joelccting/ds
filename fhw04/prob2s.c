#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 95
#define MAX_BITS 100005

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
    Node *data[MAX_CHARS * 2];
    int size;
} MinHeap;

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
    Node *n = (Node *)malloc(sizeof(Node));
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

static void free_tree(Node *root)
{
    if (root == NULL)
        return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    MinHeap heap;
    heap.size = 0;
    char tok[16];
    for (int i = 0; i < n; i++)
    {
        int f;
        scanf("%15s %d", tok, &f);
        // unsigned char ch = (unsigned char)tok[0];
        unsigned char ch;
        if (!strcmp(tok, "<space>"))
            ch = (unsigned char)32;
        else
            ch = (unsigned char)tok[0];
        heap_push(&heap, make_node(ch, f, NULL, NULL));
    }

    int ch_eat;
    while ((ch_eat = getchar()) != '\n' && ch_eat != EOF)
    {
    }

    char bits[MAX_BITS];
    if (!fgets(bits, sizeof(bits), stdin))
    {
        bits[0] = '\0';
    }
    size_t len = strlen(bits);
    while (len > 0 && (bits[len - 1] == '\n' || bits[len - 1] == '\r'))
    {
        bits[--len] = '\0';
    }

    while (heap.size > 1)
    {
        Node *a = heap_pop(&heap);
        Node *b = heap_pop(&heap);
        heap_push(&heap, make_node(0, a->freq + b->freq, a, b));
    }

    Node *root = heap.data[0];
    if (len == 0)
    {
        putchar('\n');
        free_tree(root);
        return 0;
    }

    Node *cur = root;
    for (size_t i = 0; i < len; i++)
    {
        if (bits[i] == '0')
        {
            if (!cur->left)
            {
                putchar(cur->ch);
                continue;
            }

            cur = cur->left;
        }
        else
        {
            cur = cur->right;
        }
        if (cur->left == NULL && cur->right == NULL)
        {
            putchar(cur->ch);
            cur = root;
        }
    }
    putchar('\n');

    free_tree(root);
    return 0;
}