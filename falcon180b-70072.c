//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_EDGES 5000
#define MAX_COLORS 7

int num_nodes, num_edges, num_colors;
int *graph_nodes[MAX_NODES];
int **graph_edges;
int *node_colors;

void init_graph(void)
{
    int i, j;
    for (i = 0; i < MAX_NODES; i++)
        graph_nodes[i] = NULL;
    for (i = 0; i < MAX_EDGES; i++)
        graph_edges[i] = NULL;
    node_colors = malloc(MAX_NODES * sizeof(int));
    for (i = 0; i < MAX_NODES; i++)
        node_colors[i] = -1;
}

void add_edge(int node1, int node2)
{
    graph_nodes[node1] = realloc(graph_nodes[node1], (num_nodes + 1) * sizeof(int));
    graph_nodes[node1][num_nodes] = node2;
    num_nodes++;
}

void generate_graph(void)
{
    int i, j, k;
    srand(time(NULL));
    num_nodes = rand() % MAX_NODES + 1;
    num_edges = rand() % MAX_EDGES + 1;
    for (i = 0; i < num_nodes; i++) {
        graph_nodes[i] = malloc(num_nodes * sizeof(int));
        for (j = 0; j < num_nodes; j++) {
            if (i!= j) {
                add_edge(i, j);
            }
        }
    }
}

void print_graph(void)
{
    int i, j;
    for (i = 0; i < num_nodes; i++) {
        printf("%d -> ", i);
        for (j = 0; j < num_nodes; j++) {
            if (graph_nodes[i][j]!= -1) {
                printf("%d ", graph_nodes[i][j]);
            }
        }
        printf("\n");
    }
}

int is_valid_color(int node, int color)
{
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (graph_nodes[node][i]!= -1 && node_colors[i] == color)
            return 0;
    }
    return 1;
}

void color_node(int node, int color)
{
    node_colors[node] = color;
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (graph_nodes[node][i]!= -1 && node_colors[i] == -1) {
            color_node(i, color);
        }
    }
}

int main(void)
{
    init_graph();
    generate_graph();
    print_graph();
    int i, j;
    for (i = 0; i < num_nodes; i++) {
        if (node_colors[i] == -1) {
            int color = rand() % MAX_COLORS + 1;
            while (!is_valid_color(i, color)) {
                color = rand() % MAX_COLORS + 1;
            }
            color_node(i, color);
        }
    }
    for (i = 0; i < num_nodes; i++) {
        printf("Node %d is colored with %d\n", i, node_colors[i]);
    }
    return 0;
}