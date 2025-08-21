//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
    int id;
    char name[20];
    int degree;
    bool visited;
    int *neighbors;
} Node;

Node nodes[MAX_NODES];
int num_nodes = 0;

void add_node(char *name) {
    Node *new_node = &nodes[num_nodes];
    strcpy(new_node->name, name);
    new_node->id = num_nodes;
    new_node->degree = 0;
    new_node->visited = false;
    new_node->neighbors = NULL;
    num_nodes++;
}

void add_edge(int node1_id, int node2_id) {
    Node *node1 = &nodes[node1_id];
    Node *node2 = &nodes[node2_id];
    node1->degree++;
    node2->degree++;
    int *neighbors = realloc(node1->neighbors, sizeof(int) * node1->degree);
    neighbors[node1->degree - 1] = node2_id;
    node1->neighbors = neighbors;
    neighbors = realloc(node2->neighbors, sizeof(int) * node2->degree);
    neighbors[node2->degree - 1] = node1_id;
    node2->neighbors = neighbors;
}

void dfs(int node_id) {
    Node *node = &nodes[node_id];
    if (node->visited)
        return;
    node->visited = true;
    printf("%s ", node->name);
    int *neighbors = node->neighbors;
    int num_neighbors = node->degree;
    for (int i = 0; i < num_neighbors; i++) {
        dfs(neighbors[i]);
    }
}

int main() {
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
    printf("Depth First Traversal: ");
    dfs(0);
    printf("\n");
    return 0;
}