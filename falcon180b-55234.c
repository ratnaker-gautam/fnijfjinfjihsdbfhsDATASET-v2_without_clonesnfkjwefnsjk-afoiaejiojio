//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define MAX_EDGES 2000

typedef struct node {
    int id;
    char name[20];
    struct node* parent;
    struct node* children[MAX_NODES];
    int num_children;
} Node;

typedef struct edge {
    int weight;
    Node* from;
    Node* to;
} Edge;

void add_edge(Edge* edge, Node* from, Node* to) {
    edge->from = from;
    edge->to = to;
}

void add_child(Node* parent, Node* child) {
    int i = 0;
    while (i < parent->num_children && parent->children[i]!= NULL) {
        i++;
    }
    parent->children[i] = child;
    parent->num_children++;
    child->parent = parent;
}

void print_node(Node* node) {
    printf("Node %d: %s\n", node->id, node->name);
}

void print_edges(Edge* edges, int num_edges) {
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: %d -> %d\n", i, edges[i].from->id, edges[i].to->id);
    }
}

int main() {
    Node nodes[MAX_NODES];
    Edge edges[MAX_EDGES];

    int num_nodes = 0;
    int num_edges = 0;

    int start_node_id = 0;
    int end_node_id = 0;

    printf("Enter the number of nodes: ");
    scanf("%d", &num_nodes);

    for (int i = 0; i < num_nodes; i++) {
        printf("Enter the ID and name of node %d: ", i);
        scanf("%d%s", &nodes[i].id, nodes[i].name);
    }

    printf("Enter the start node ID: ");
    scanf("%d", &start_node_id);

    printf("Enter the end node ID: ");
    scanf("%d", &end_node_id);

    add_child(nodes + start_node_id, nodes + end_node_id);

    return 0;
}