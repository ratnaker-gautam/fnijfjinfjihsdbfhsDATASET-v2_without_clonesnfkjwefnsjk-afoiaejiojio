//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    char name[20];
    int degree;
    int *adjacent;
} Node;

void init_node(Node *node, int id, char *name) {
    node->id = id;
    strcpy(node->name, name);
    node->degree = 0;
    node->adjacent = NULL;
}

void add_edge(Node *node1, Node *node2) {
    int *adjacent = realloc(node1->adjacent, sizeof(int) * ++node1->degree);
    adjacent[node1->degree - 1] = node2->id;
    node1->adjacent = adjacent;

    adjacent = realloc(node2->adjacent, sizeof(int) * ++node2->degree);
    adjacent[node2->degree - 1] = node1->id;
    node2->adjacent = adjacent;
}

void print_node(Node *node) {
    printf("Node %d: %s\n", node->id, node->name);
}

void print_edges(Node *node) {
    printf("Edges:\n");
    for (int i = 0; i < node->degree; i++) {
        printf(" - Node %d\n", node->adjacent[i]);
    }
}

int main() {
    Node nodes[MAX_NODES];
    int num_nodes = 0;
    char input[100];

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (input[0] == 'N') {
            sscanf(input, "N %d %s", &num_nodes, input);
            init_node(&nodes[num_nodes], num_nodes, input);
        } else if (input[0] == 'E') {
            sscanf(input, "E %d %d", &num_nodes, &num_nodes);
            add_edge(&nodes[num_nodes - 1], &nodes[num_nodes]);
        }
    }

    for (int i = 0; i < num_nodes; i++) {
        print_node(&nodes[i]);
        print_edges(&nodes[i]);
    }

    return 0;
}