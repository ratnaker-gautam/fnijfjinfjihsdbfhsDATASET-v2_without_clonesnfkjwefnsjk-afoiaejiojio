//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_CONNECTIONS 10000

struct node {
    int id;
    char name[64];
    int connections;
    int *neighbors;
};

void add_connection(struct node *a, struct node *b) {
    a->connections++;
    b->connections++;
    a->neighbors = realloc(a->neighbors, sizeof(int) * a->connections);
    b->neighbors = realloc(b->neighbors, sizeof(int) * b->connections);
    a->neighbors[a->connections - 1] = b->id;
    b->neighbors[b->connections - 1] = a->id;
}

void print_node(struct node *node) {
    printf("Node %d: %s\n", node->id, node->name);
    printf("Connections: %d\n", node->connections);
    printf("Neighbors: ");
    for (int i = 0; i < node->connections; i++) {
        printf("%d ", node->neighbors[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    struct node nodes[MAX_NODES];
    int num_nodes = 0;
    int num_connections = 0;
    int i, j, k;

    for (i = 0; i < MAX_NODES; i++) {
        nodes[i].id = i;
        sprintf(nodes[i].name, "Node %d", i);
        nodes[i].connections = 0;
        nodes[i].neighbors = NULL;
    }

    printf("Enter number of nodes: ");
    scanf("%d", &num_nodes);

    for (i = 0; i < num_nodes; i++) {
        nodes[i].neighbors = malloc(sizeof(int));
        nodes[i].neighbors[0] = -1;
    }

    printf("Enter number of connections: ");
    scanf("%d", &num_connections);

    for (i = 0; i < num_connections; i++) {
        printf("Enter connection (%d-%d): ", rand() % num_nodes, rand() % num_nodes);
        int a, b;
        scanf("%d %d", &a, &b);
        add_connection(&nodes[a], &nodes[b]);
    }

    for (i = 0; i < num_nodes; i++) {
        print_node(&nodes[i]);
    }

    return 0;
}