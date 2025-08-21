//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 500

typedef struct {
    char name[10];
    int id;
    int links[MAX_LINKS];
    int num_links;
} node_t;

node_t nodes[MAX_NODES];

int num_nodes = 0;

void add_node(char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].num_links = 0;
    num_nodes++;
}

void add_link(int node1, int node2) {
    if (node1 < 0 || node1 >= num_nodes || node2 < 0 || node2 >= num_nodes) {
        printf("Error: Invalid node IDs.\n");
        exit(1);
    }
    if (nodes[node1].num_links >= MAX_LINKS) {
        printf("Error: Maximum number of links reached for node %s.\n", nodes[node1].name);
        exit(1);
    }
    nodes[node1].links[nodes[node1].num_links++] = node2;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d: %s\n", i, nodes[i].name);
    }
}

void print_links() {
    printf("Links:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d links:\n", i);
        for (int j = 0; j < nodes[i].num_links; j++) {
            printf(" %d", nodes[i].links[j]);
        }
        printf("\n");
    }
}

int main() {
    add_node("Alice");
    add_node("Bob");
    add_node("Charlie");
    add_link(0, 1);
    add_link(1, 2);
    add_link(2, 0);
    print_nodes();
    print_links();
    return 0;
}