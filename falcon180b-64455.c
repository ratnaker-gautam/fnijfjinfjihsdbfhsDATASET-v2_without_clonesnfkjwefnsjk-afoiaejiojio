//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_COMPONENTS 10

typedef struct node {
    int id;
    int degree;
    int visited;
    struct node *edges[MAX_EDGES];
} Node;

typedef struct component {
    int size;
    Node *nodes[MAX_NODES];
} Component;

void add_edge(Node *node1, Node *node2) {
    int i;
    for (i = 0; i < node1->degree; i++) {
        if (node1->edges[i] == NULL) {
            node1->edges[i] = node2;
            node2->degree++;
            return;
        }
    }
    printf("Error: Node %d is full.\n", node1->id);
    exit(1);
}

void dfs(Node *node, int component_index) {
    node->visited = 1;
    printf("Node %d is part of component %d.\n", node->id, component_index);
    Component *component = malloc(sizeof(Component));
    component->size = 0;
    component->nodes[component->size++] = node;
    int i;
    for (i = 0; i < node->degree; i++) {
        if (node->edges[i]!= NULL &&!node->edges[i]->visited) {
            dfs(node->edges[i], component_index);
        }
    }
}

int main() {
    int i, j;
    Node nodes[MAX_NODES];
    for (i = 0; i < MAX_NODES; i++) {
        nodes[i].id = i;
        nodes[i].degree = 0;
        nodes[i].visited = 0;
        nodes[i].edges[0] = NULL;
    }
    for (i = 0; i < MAX_EDGES; i++) {
        int node1, node2;
        scanf("%d %d", &node1, &node2);
        add_edge(&nodes[node1], &nodes[node2]);
    }
    int components = 0;
    for (i = 0; i < MAX_NODES; i++) {
        if (!nodes[i].visited) {
            components++;
            dfs(&nodes[i], components);
        }
    }
    printf("There are %d connected components.\n", components);
    return 0;
}