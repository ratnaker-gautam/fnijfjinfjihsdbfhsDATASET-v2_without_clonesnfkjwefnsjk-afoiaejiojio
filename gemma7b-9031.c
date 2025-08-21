//Gemma-7B DATASET v1.0 Category: Huffman Coding Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 256

void huffman_code(char **codes, int **frequencies, char **symbol, int symbols)
{
    int i, j, k, min, max, tree_size = symbols + 1;
    char **tree = (char **)malloc(tree_size * sizeof(char *));
    int *parent = (int *)malloc(tree_size * sizeof(int));
    int *left = (int *)malloc(tree_size * sizeof(int));
    int *right = (int *)malloc(tree_size * sizeof(int));

    for (i = 0; i < symbols; i++)
    {
        codes[i] = "";
        frequencies[i] = 0;
    }

    for (i = 0; i < symbols; i++)
    {
        scanf("%c %d", symbol[i], &frequencies[i]);
    }

    build_tree(tree, parent, left, right, frequencies, symbols);

    for (i = 0; i < symbols; i++)
    {
        codes[i] = tree[i];
    }

    free(tree);
    free(parent);
    free(left);
    free(right);
}

void build_tree(char **tree, int **parent, int **left, int **right, int **frequencies, int symbols)
{
    int i, min, max, nodes = symbols + 1;
    tree = (char **)malloc(nodes * sizeof(char *));
    parent = (int *)malloc(nodes * sizeof(int));
    left = (int *)malloc(nodes * sizeof(int));
    right = (int *)malloc(nodes * sizeof(int));

    for (i = 0; i < symbols; i++)
    {
        tree[i] = NULL;
        parent[i] = -1;
        left[i] = -1;
        right[i] = -1;
    }

    min = 0;
    max = frequencies[0];

    for (i = 1; i < symbols; i++)
    {
        if (frequencies[i] > max)
        {
            max = frequencies[i];
        }
    }

    build_node(tree, parent, left, right, frequencies, symbols, min, max);
}

void build_node(char **tree, int **parent, int **left, int **right, int **frequencies, int symbols, int min, int max)
{
    int i, nodes = symbols + 1, total = 0, min_node, max_node;
    tree = (char **)realloc(tree, nodes * sizeof(char *));
    parent = (int *)realloc(parent, nodes * sizeof(int));
    left = (int *)realloc(left, nodes * sizeof(int));
    right = (int *)realloc(right, nodes * sizeof(int));

    for (i = 0; i < symbols; i++)
    {
        total += frequencies[i];
    }

    min_node = min;
    max_node = max - 1;

    if (total - min_node - max_node > 1)
    {
        node_creation(tree, parent, left, right, frequencies, symbols, min_node, max_node);
    }
    else
    {
        tree[0] = "0";
        tree[1] = "1";
    }
}

void node_creation(char **tree, int **parent, int **left, int **right, int **frequencies, int symbols, int min_node, int max_node)
{
    int i, new_node, min_freq, max_freq, total = 0;
    tree = (char **)realloc(tree, (max_node + 1) * sizeof(char *));
    parent = (int *)realloc(parent, (max_node + 1) * sizeof(int));
    left = (int *)realloc(left, (max_node + 1) * sizeof(int));
    right = (int *)realloc(right, (max_node + 1) * sizeof(int));

    for (i = 0; i < symbols; i++)
    {
        total += frequencies[i];
    }

    min_freq = frequencies[min_node];
    max_freq = frequencies[max_node];

    new_node = max_node + 1;

    tree[new_node] = "";
    parent[new_node] = -1;
    left[new_node] = min_node;
    right[new_node] = max_node;

    frequencies[new_node] = min_freq + max_freq - total;

    if (frequencies[new_node] > 0)
    {
        node_creation(tree, parent, left, right, frequencies, symbols, min_node, max_node);
    }
}

int main()
{
    char **codes = (char **)malloc(MAX * sizeof(char *));
    int **frequencies = (int *)malloc(MAX * sizeof(int));
    char **symbol = (char *)malloc(MAX * sizeof(char));

    huffman_code(codes, frequencies, symbol, MAX);

    for (int i = 0; i < MAX; i++)
    {
        printf("%c: %s\n", symbol[i], codes[i]);
    }

    free(codes);
    free(frequencies);
    free(symbol);

    return 0;
}