//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 200

typedef struct {
    int id;
    char name[32];
    int links[MAX_LINKS];
    int num_links;
} node_t;

node_t nodes[MAX_NODES];

void add_node(int id, char* name) {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        if (nodes[i].id == -1) {
            nodes[i].id = id;
            strncpy(nodes[i].name, name, 31);
            nodes[i].name[31] = '\0';
            nodes[i].num_links = 0;
            return;
        }
    }
    printf("Error: Maximum number of nodes reached.\n");
    exit(1);
}

void add_link(int node1_id, int node2_id) {
    int i;
    for (i = 0; i < MAX_LINKS; i++) {
        if (nodes[node1_id].links[i] == -1) {
            nodes[node1_id].links[i] = node2_id;
            nodes[node1_id].num_links++;
            return;
        }
    }
    printf("Error: Maximum number of links reached.\n");
    exit(1);
}

void print_nodes() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        if (nodes[i].id!= -1) {
            printf("Node %d: %s\n", nodes[i].id, nodes[i].name);
            printf("Links: ");
            int j;
            for (j = 0; j < nodes[i].num_links; j++) {
                printf("%d ", nodes[i].links[j]);
            }
            printf("\n");
        }
    }
}

int main() {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        nodes[i].id = -1;
    }
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_link(1, 2);
    add_link(2, 3);
    print_nodes();
    return 0;
}