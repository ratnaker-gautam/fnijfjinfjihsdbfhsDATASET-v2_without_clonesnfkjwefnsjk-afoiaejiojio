//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    char name[20];
    int is_visited;
} Node;

typedef struct {
    Node* from_node;
    Node* to_node;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].is_visited = 0;
    num_nodes++;
}

void add_edge(char* from_name, char* to_name, int weight) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, from_name) == 0) {
            edges[num_edges].from_node = &nodes[i];
            for (int j = 0; j < num_nodes; j++) {
                if (strcmp(nodes[j].name, to_name) == 0) {
                    edges[num_edges].to_node = &nodes[j];
                    edges[num_edges].weight = weight;
                    num_edges++;
                    return;
                }
            }
        }
    }
}

void dfs(Node* node) {
    node->is_visited = 1;
    printf("%s ", node->name);
    for (int i = 0; i < num_edges; i++) {
        if (edges[i].from_node == node &&!edges[i].to_node->is_visited) {
            dfs(edges[i].to_node);
        }
    }
}

int main() {
    add_node("Alice");
    add_node("Bob");
    add_node("Charlie");
    add_node("Dave");

    add_edge("Alice", "Bob", 5);
    add_edge("Alice", "Charlie", 10);
    add_edge("Bob", "Dave", 15);

    printf("Network Topology:\n");
    for (int i = 0; i < num_nodes; i++) {
        if (!nodes[i].is_visited) {
            dfs(&nodes[i]);
            printf("\n");
        }
    }

    return 0;
}