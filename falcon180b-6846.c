//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: dynamic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define MAX_NODES 1000
#define MAX_COLORS 100

int graph[MAX_NODES][MAX_NODES];
int colors[MAX_NODES];
int num_colors;

void init_graph() {
    int i, j;
    for(i = 0; i < MAX_NODES; i++) {
        for(j = 0; j < MAX_NODES; j++) {
            graph[i][j] = 0;
        }
    }
}

void add_edge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void color_graph(int node, int color) {
    colors[node] = color;
    for(int i = 0; i < MAX_NODES; i++) {
        if(graph[node][i] == 1 && colors[i] == -1) {
            color_graph(i, color);
        }
    }
}

int get_color(int node) {
    return colors[node];
}

int main() {
    srand(time(NULL));
    init_graph();
    int nodes, edges;
    printf("Enter the number of nodes and edges: ");
    scanf("%d %d", &nodes, &edges);
    printf("Enter the edges (node1 node2): ");
    for(int i = 0; i < edges; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        add_edge(u, v);
    }
    printf("Coloring the graph...\n");
    color_graph(0, rand() % MAX_COLORS);
    printf("The graph has been colored with %d colors.\n", num_colors);
    printf("The coloring of the graph is:\n");
    for(int i = 0; i < nodes; i++) {
        printf("Node %d is colored with %d\n", i, get_color(i));
    }
    return 0;
}