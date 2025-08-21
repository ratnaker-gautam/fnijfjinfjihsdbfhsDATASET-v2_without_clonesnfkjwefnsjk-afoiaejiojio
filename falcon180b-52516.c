//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_COLORS 10

typedef struct {
    int id;
    int color;
} Node;

Node nodes[MAX_NODES];
int num_nodes;
int num_colors;

void init() {
    num_nodes = 0;
    num_colors = 1;
}

void add_node(int id) {
    nodes[num_nodes].id = id;
    nodes[num_nodes].color = 0;
    num_nodes++;
}

void add_edge(int node1, int node2) {
    nodes[node1].color |= (1 << nodes[node2].color);
    nodes[node2].color |= (1 << nodes[node1].color);
}

bool is_valid_color(int color) {
    for (int i = 0; i < num_nodes; i++) {
        if ((color & nodes[i].color)!= 0) {
            return false;
        }
    }
    return true;
}

void color_node(int node_id, int color) {
    nodes[node_id].color = color;
    for (int i = 0; i < num_nodes; i++) {
        if ((color & nodes[i].color)!= 0) {
            nodes[i].color = (nodes[i].color ^ color) | (color << 1);
        }
    }
}

int main() {
    init();

    // add nodes
    add_node(1);
    add_node(2);
    add_node(3);
    add_node(4);
    add_node(5);

    // add edges
    add_edge(1, 2);
    add_edge(2, 3);
    add_edge(2, 4);
    add_edge(3, 4);

    // color nodes
    int color = 0;
    while (num_colors < MAX_COLORS) {
        if (is_valid_color(color)) {
            color_node(1, color);
            num_colors++;
        }
        color++;
    }

    // print results
    for (int i = 0; i < num_nodes; i++) {
        printf("%d: %d\n", nodes[i].id, nodes[i].color);
    }

    return 0;
}