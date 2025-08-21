//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int color;
    int id;
} node_t;

typedef struct {
    node_t *nodes;
    int num_nodes;
} graph_t;

graph_t *create_graph(int num_nodes) {
    graph_t *g = malloc(sizeof(graph_t));
    g->nodes = malloc(num_nodes * sizeof(node_t));
    g->num_nodes = num_nodes;

    for (int i = 0; i < num_nodes; i++) {
        g->nodes[i].color = -1;
        g->nodes[i].id = i;
    }

    return g;
}

void free_graph(graph_t *g) {
    free(g->nodes);
    free(g);
}

void print_graph(graph_t *g) {
    for (int i = 0; i < g->num_nodes; i++) {
        printf("%d ", g->nodes[i].id);
    }
    printf("\n");
}

void color_node(graph_t *g, int node_id, int color) {
    g->nodes[node_id].color = color;
}

int get_color(graph_t *g, int node_id) {
    return g->nodes[node_id].color;
}

int get_num_nodes(graph_t *g) {
    return g->num_nodes;
}

int is_valid_color(int color) {
    return color >= 0 && color < 6;
}

void color_graph(graph_t *g) {
    int colors[6] = {0, 1, 2, 3, 4, 5};
    srand(time(NULL));
    shuffle(colors, 6);

    for (int i = 0; i < g->num_nodes; i++) {
        int color = colors[i];
        while (!is_valid_color(color)) {
            color = rand() % 6;
        }
        color_node(g, i, color);
    }
}

void shuffle(int array[], int n) {
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    int num_nodes = 6;
    graph_t *g = create_graph(num_nodes);

    color_graph(g);

    print_graph(g);

    free_graph(g);

    return 0;
}