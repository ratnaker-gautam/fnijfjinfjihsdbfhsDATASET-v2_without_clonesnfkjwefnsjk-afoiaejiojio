//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define V 5
#define MAX_COLOR 6

typedef struct {
    int adj_matrix[V][V];
    int color[V];
} Graph;

void print_graph(Graph g);
bool is_valid_color(Graph g, int v, int c);
bool graph_coloring(Graph g);

int main() {
    srand(time(NULL));
    Graph g;
    int i, j;

    for (i = 0; i < V; ++i) {
        for (j = 0; j < V; ++j) {
            if (i == j) continue;
            g.adj_matrix[i][j] = rand() % 10 + 1;
        }
    }

    printf("Graph Adjacency Matrix:\n");
    print_graph(g);

    if (graph_coloring(g)) {
        printf("Graph Colored Successfully!\n");
        printf("Graph Coloring:\n");
        print_graph(g);
    } else {
        printf("Graph cannot be colored with given colors.\n");
    }

    return 0;
}

void print_graph(Graph g) {
    int i, j;

    for (i = 0; i < V; ++i) {
        for (j = 0; j < V; ++j) {
            printf("%d ", g.adj_matrix[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_color(Graph g, int v, int c) {
    for (int i = 0; i < V; ++i) {
        if (g.adj_matrix[v][i] != 0 && g.color[i] == c) {
            return false;
        }
    }

    return true;
}

bool graph_coloring(Graph g) {
    int i, c, best_color;

    for (i = 0; i < V; ++i) {
        bool assigned = false;

        for (c = 1; c <= MAX_COLOR; ++c) {
            if (is_valid_color(g, i, c)) {
                g.color[i] = c;
                assigned = true;
                break;
            }
        }

        if (!assigned) {
            return false;
        }

        best_color = c;
    }

    return true;
}