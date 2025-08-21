//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_LINKS 100

typedef struct {
    char name[30];
    int id;
    bool is_router;
    struct {
        int to_node;
        int bandwidth;
    } links[MAX_LINKS];
    int num_links;
} Node;

Node nodes[MAX_NODES];
int num_nodes = 0;

void add_node(char* name, int id, bool is_router) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        return;
    }
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            printf("Error: Duplicate node name.\n");
            return;
        }
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = id;
    nodes[num_nodes].is_router = is_router;
    num_nodes++;
}

void add_link(int from_node, int to_node, int bandwidth) {
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (nodes[i].id == from_node) {
            if (nodes[i].num_links >= MAX_LINKS) {
                printf("Error: Maximum number of links for node reached.\n");
                return;
            }
            nodes[i].links[nodes[i].num_links].to_node = to_node;
            nodes[i].links[nodes[i].num_links].bandwidth = bandwidth;
            nodes[i].num_links++;
            break;
        }
    }
}

void print_nodes() {
    printf("Nodes:\n");
    int i;
    for (i = 0; i < num_nodes; i++) {
        printf("%d. %s (%d)\n", i+1, nodes[i].name, nodes[i].id);
    }
}

void print_links() {
    printf("\nLinks:\n");
    int i, j;
    for (i = 0; i < num_nodes; i++) {
        printf("%d. %s:\n", i+1, nodes[i].name);
        for (j = 0; j < nodes[i].num_links; j++) {
            printf("   To node %d, bandwidth %d\n", nodes[i].links[j].to_node, nodes[i].links[j].bandwidth);
        }
    }
}

int main() {
    add_node("Node 1", 1, true);
    add_node("Node 2", 2, false);
    add_node("Node 3", 3, false);
    add_link(1, 2, 100);
    add_link(1, 3, 200);
    add_link(2, 3, 300);
    print_nodes();
    print_links();
    return 0;
}