//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_EDGES 2000

typedef struct node {
    int id;
    char name[50];
    int degree;
    struct node *neighbors[MAX_EDGES];
} Node;

Node nodes[MAX_NODES];
int num_nodes = 0;

void add_node(char *name) {
    Node *new_node = &nodes[num_nodes];
    strcpy(new_node->name, name);
    new_node->id = num_nodes;
    new_node->degree = 0;
    num_nodes++;
}

void add_edge(int src, int dest) {
    Node *src_node = &nodes[src];
    Node *dest_node = &nodes[dest];
    src_node->neighbors[src_node->degree++] = dest_node;
    dest_node->neighbors[dest_node->degree++] = src_node;
}

void print_graph() {
    for (int i = 0; i < num_nodes; i++) {
        Node *node = &nodes[i];
        printf("Node %d: %s\n", node->id, node->name);
        for (int j = 0; j < node->degree; j++) {
            printf(" -> Node %d: %s\n", node->neighbors[j]->id, node->neighbors[j]->name);
        }
    }
}

int main() {
    srand(time(NULL));
    add_node("A");
    add_node("B");
    add_node("C");
    add_node("D");
    add_node("E");
    add_edge(0, 1);
    add_edge(0, 2);
    add_edge(1, 3);
    add_edge(2, 3);
    add_edge(2, 4);
    print_graph();
    return 0;
}