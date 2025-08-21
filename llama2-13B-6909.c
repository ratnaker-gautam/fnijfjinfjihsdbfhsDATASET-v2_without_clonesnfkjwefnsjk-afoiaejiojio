//LLAMA2-13B DATASET v1.0 Category: Graph representation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_NODES 100
#define MAX_EDGES 100

typedef struct node {
    int id;
    char name[50];
    struct node *next;
} node_t;

typedef struct edge {
    int from;
    int to;
    struct edge *next;
} edge_t;

node_t *nodes = NULL;
edge_t *edges = NULL;

void init_graph() {
    nodes = (node_t *)calloc(MAX_NODES, sizeof(node_t));
    edges = (edge_t *)calloc(MAX_EDGES, sizeof(edge_t));
}

void add_node(int id, char *name) {
    node_t *new_node = (node_t *)calloc(1, sizeof(node_t));
    new_node->id = id;
    strcpy(new_node->name, name);
    new_node->next = NULL;
    if (nodes == NULL) {
        nodes = new_node;
    } else {
        nodes->next = new_node;
    }
    nodes = new_node;
}

void add_edge(int from, int to) {
    edge_t *new_edge = (edge_t *)calloc(1, sizeof(edge_t));
    new_edge->from = from;
    new_edge->to = to;
    new_edge->next = edges;
    edges = new_edge;
}

void traverse_graph() {
    node_t *current = nodes;
    while (current != NULL) {
        printf("Visiting node %d (%s)\n", current->id, current->name);
        current = current->next;
    }
}

int main() {
    init_graph();

    // Add some nodes and edges
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_edge(1, 2);
    add_edge(2, 3);

    // Traverse the graph
    traverse_graph();

    // Remove a node and its edges
    remove_node(2);

    // Traverse the graph again
    traverse_graph();

    return 0;
}

void remove_node(int id) {
    node_t *current = nodes;
    node_t *prev = NULL;
    while (current != NULL) {
        if (current->id == id) {
            if (prev == NULL) {
                nodes = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}