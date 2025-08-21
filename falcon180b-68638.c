//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_NODES 10
#define NUM_EDGES 20

typedef struct {
    int id;
    int x, y;
} Node;

Node nodes[NUM_NODES];
int edges[NUM_EDGES][2];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_NODES; i++) {
        nodes[i].id = i;
        nodes[i].x = rand() % 100;
        nodes[i].y = rand() % 100;
    }
    for (int i = 0; i < NUM_EDGES; i++) {
        int u = rand() % NUM_NODES;
        int v = rand() % NUM_NODES;
        while (u == v) {
            v = rand() % NUM_NODES;
        }
        edges[i][0] = u;
        edges[i][1] = v;
    }
}

void draw_node(Node node) {
    printf("Circle at (%d, %d) with label '%d'\n", node.x, node.y, node.id);
}

void draw_edge(int u, int v) {
    printf("Edge from %d to %d\n", u, v);
}

void draw_graph() {
    for (int i = 0; i < NUM_NODES; i++) {
        draw_node(nodes[i]);
    }
    for (int i = 0; i < NUM_EDGES; i++) {
        draw_edge(edges[i][0], edges[i][1]);
    }
}

int main() {
    init();
    draw_graph();
    return 0;
}