//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 10000
#define MAX_EDGES 100000
#define MAX_COLORS 7

int adj_matrix[MAX_NODES][MAX_NODES] = {0};
int n_nodes, n_edges;
int color[MAX_NODES];

void init_graph() {
    FILE *file;
    file = fopen("graph.txt", "r");
    if (!file) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fscanf(file, "%d %d", &n_nodes, &n_edges);
    printf("Number of nodes: %d\n", n_nodes);
    printf("Number of edges: %d\n", n_edges);

    int u, v;
    for (int i = 0; i < n_edges; i++) {
        fscanf(file, "%d %d", &u, &v);
        adj_matrix[u][v] = 1;
        adj_matrix[v][u] = 1;
    }

    fclose(file);
}

void color_graph() {
    int start_node = rand() % n_nodes;
    int current_color = rand() % MAX_COLORS;
    color[start_node] = current_color;

    for (int i = 0; i < n_nodes; i++) {
        if (i!= start_node && color[i] == -1) {
            int new_color = rand() % MAX_COLORS;
            while (new_color == current_color) {
                new_color = rand() % MAX_COLORS;
            }
            color[i] = new_color;
            current_color = new_color;
        }
    }
}

void print_graph() {
    for (int i = 0; i < n_nodes; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < n_nodes; i++) {
        printf("%d ", color[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    init_graph();
    color_graph();
    print_graph();

    return 0;
}