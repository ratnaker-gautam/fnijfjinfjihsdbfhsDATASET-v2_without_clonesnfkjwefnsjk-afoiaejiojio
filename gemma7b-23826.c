//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 10

typedef struct Node {
    int index;
    struct Node** neighbors;
} Node;

void map_topology(Node* node) {
    printf("Node %d: ", node->index);
    for (int i = 0; node->neighbors[i] != NULL; i++) {
        printf("-> Neighbor %d ", node->neighbors[i]->index);
    }
    printf("\n");
}

int main() {
    Node* nodes[MAX_VERTICES];
    for (int i = 0; i < MAX_VERTICES; i++) {
        nodes[i] = NULL;
    }

    // Create a sample topology
    nodes[0] = malloc(sizeof(Node));
    nodes[0]->index = 0;
    nodes[0]->neighbors = malloc(sizeof(Node*) * MAX_VERTICES);
    nodes[0]->neighbors[0] = nodes[1];
    nodes[0]->neighbors[1] = nodes[2];

    nodes[1] = malloc(sizeof(Node));
    nodes[1]->index = 1;
    nodes[1]->neighbors = malloc(sizeof(Node*) * MAX_VERTICES);
    nodes[1]->neighbors[0] = nodes[0];
    nodes[1]->neighbors[1] = nodes[3];

    nodes[2] = malloc(sizeof(Node));
    nodes[2]->index = 2;
    nodes[2]->neighbors = malloc(sizeof(Node*) * MAX_VERTICES);
    nodes[2]->neighbors[0] = nodes[0];
    nodes[2]->neighbors[1] = nodes[3];

    nodes[3] = malloc(sizeof(Node));
    nodes[3]->index = 3;
    nodes[3]->neighbors = malloc(sizeof(Node*) * MAX_VERTICES);
    nodes[3]->neighbors[0] = nodes[1];
    nodes[3]->neighbors[1] = nodes[2];

    map_topology(nodes[0]);
    map_topology(nodes[1]);
    map_topology(nodes[2]);
    map_topology(nodes[3]);

    return 0;
}