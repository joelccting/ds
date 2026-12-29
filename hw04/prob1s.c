/**
 * Gemini code for Computer-based Test
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 95
#define MAX_LEN 100005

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
        // n->min_char = left->min_char;
        n->min_char = ((left->min_char < right->min_char) ? left->min_char : right->min_char);
    }
    return n;
}

static void build_codes(Node *root, char *buf, int depth, char codes[MAX_CHARS][MAX_CHARS + 5])
{
    if (root == NULL)
        return;
    if (root->left == NULL && root->right == NULL)
    {
        if (depth == 0)
        {
            buf[depth] = '0';
            buf[depth + 1] = '\0';
        }
        else
            buf[depth] = '\0';
        strcpy(codes[root->ch - 32], buf);
        return;
    }
    buf[depth] = '0';
    build_codes(root->left, buf, depth + 1, codes);
    buf[depth] = '1';
    build_codes(root->right, buf, depth + 1, codes);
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
    char s[MAX_LEN];
    if (!fgets(s, sizeof(s), stdin))
        return 0;
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r'))
    {
        s[--len] = '\0';
    }

    int freq[MAX_CHARS] = {0};
    for (size_t i = 0; i < len; i++)
    {
        unsigned char c = (unsigned char)s[i];
        if (c >= 32 && c <= 126)
        {
            freq[c - 32]++;
        }
    }

    MinHeap heap;
    heap.size = 0;
    for (int i = 0; i < MAX_CHARS; i++)
    {
        if (freq[i] > 0)
        {
            heap_push(&heap, make_node((unsigned char)(i + 32), freq[i], NULL, NULL));
        }
    }

    while (heap.size > 1)
    {
        Node *a = heap_pop(&heap);
        Node *b = heap_pop(&heap);
        heap_push(&heap, make_node(0, a->freq + b->freq, a, b));
    }

    Node *root = heap.data[0];
    char codes[MAX_CHARS][MAX_CHARS + 5];
    memset(codes, 0, sizeof(codes));
    char buf[MAX_CHARS + 5];
    build_codes(root, buf, 0, codes);

    for (int i = 0; i < MAX_CHARS; i++)
    {
        if (freq[i] > 0)
        {
            if (i != 0)
            printf("%c %s\n", (char)(i + 32), codes[i]);
            else
            printf("<space> %s\n", codes[i]);
        }
    }

    for (size_t i = 0; i < len; i++)
    {
        printf("%s", codes[(unsigned char)s[i] - 32]);
    }
    printf("\n");

    free_tree(root);
    return 0;
}