//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct Node
{
    int freq;
    char ch;
    struct Node *left;
    struct Node *right;
} Node;

struct Node *nodes[256] = {NULL};
int ntop = 0;
struct Node *top = NULL;

void swap(struct Node *a, struct Node *b)
{
    int tmp;
    tmp = a->freq;
    a->freq = b->freq;
    b->freq = tmp;
    char ctmp;
    ctmp = a->ch;
    a->ch = b->ch;
    b->ch = ctmp;
    struct Node *ttmp;
    ttmp = a->left;
    a->left = b->left;
    b->left = ttmp;
    ttmp = a->right;
    a->right = b->right;
    b->right = ttmp;
}

void minheapify(int i)
{
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int smallest = i;
    if (left < ntop && nodes[left]->freq < nodes[smallest]->freq)
        smallest = left;
    if (right < ntop && nodes[right]->freq < nodes[smallest]->freq)
        smallest = right;
    if (smallest != i)
    {
        swap(nodes[i], nodes[smallest]);
        minheapify(smallest);
    }
}

struct Node *pop()
{
    if (ntop == 0)
        return NULL;
    ntop--;
    struct Node *ret = nodes[0];
    nodes[0] = nodes[ntop];
    minheapify(0);
    return ret;
}

void buildheap(int n)
{
    int i;
    for (i = n / 2 - 1; i >= 0; i--)
        minheapify(i);
}

struct Node *findmin(struct Node *nodes[], int n)
{
    struct Node *min = nodes[0];
    int i;
    for (i = 1; i < n; i++)
        if (nodes[i]->freq < min->freq)
            min = nodes[i];
    return min;
}

void insert(struct Node *node)
{
    int i = ntop++;
    while (i > 0 && nodes[i / 2]->freq > node->freq)
    {
        nodes[i] = nodes[i / 2];
        i = i / 2;
    }
    nodes[i] = node;
}

void printpath(struct Node *root, char path[])
{
    if (root->left == NULL && root->right == NULL)
    {
        printf("%s %c\n", path, root->ch);
        return;
    }
    if (root->left)
    {
        path[strlen(path)] = '0';
        printpath(root->left, path);
        path[strlen(path) - 1] = '\0';
    }
    if (root->right)
    {
        path[strlen(path)] = '1';
        printpath(root->right, path);
        path[strlen(path) - 1] = '\0';
    }
}

void huffman(char *str, int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        struct Node *node = (struct Node *)malloc(sizeof(struct Node));
        node->ch = str[i];
        node->freq = 1;
        node->left = NULL;
        node->right = NULL;
        nodes[ntop++] = node;
    }
    buildheap(ntop);
    while (ntop > 1)
    {
        struct Node *left = pop();
        struct Node *right = pop();
        struct Node *node = (struct Node *)malloc(sizeof(struct Node));
        node->freq = left->freq + right->freq;
        node->left = left;
        node->right = right;
        insert(node);
        top = node;
    }
    char path[1000];
    printpath(top, path);
}

int main()
{
    char str[] = "AAAABBBBCCCCCCDDDEEEEEEEEEEEEEEEEEEEFFFFFFGGGGGGGGGGGGG";
    huffman(str, strlen(str));
    return 0;
}