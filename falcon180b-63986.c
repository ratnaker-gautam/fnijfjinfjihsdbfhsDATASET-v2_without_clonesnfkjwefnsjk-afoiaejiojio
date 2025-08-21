//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 1000

typedef struct {
    char name[20];
    int node_id;
} Node;

typedef struct {
    int src_node_id;
    int dst_node_id;
    int link_id;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];

int num_nodes = 0;
int num_links = 0;

void add_node(char *name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        return;
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].node_id = num_nodes;
    num_nodes++;
}

int get_node_id(char *name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return nodes[i].node_id;
        }
    }
    return -1;
}

void add_link(int src_node_id, int dst_node_id) {
    if (num_links >= MAX_LINKS) {
        printf("Error: Maximum number of links reached.\n");
        return;
    }
    links[num_links].src_node_id = src_node_id;
    links[num_links].dst_node_id = dst_node_id;
    links[num_links].link_id = num_links;
    num_links++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d. %s\n", i, nodes[i].name);
    }
}

void print_links() {
    printf("\nLinks:\n");
    for (int i = 0; i < num_links; i++) {
        printf("%d. %d -> %d\n", i, links[i].src_node_id, links[i].dst_node_id);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");
    add_node("Node 5");

    add_link(0, 1);
    add_link(1, 2);
    add_link(2, 3);
    add_link(3, 4);

    print_nodes();
    print_links();

    return 0;
}