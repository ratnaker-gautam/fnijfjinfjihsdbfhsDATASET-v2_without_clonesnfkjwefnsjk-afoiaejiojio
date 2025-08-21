//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>

#define MAX_NODES 100
#define MAX_LINKS 100
#define NODE_NAME_LEN 20
#define LINK_NAME_LEN 20

typedef struct {
    char name[NODE_NAME_LEN];
    int num_links;
    int link_index[MAX_LINKS];
} Node;

typedef struct {
    char name[LINK_NAME_LEN];
    int node_index[2];
} Link;

Node nodes[MAX_NODES];
int num_nodes = 0;

Link links[MAX_LINKS];
int num_links = 0;

void add_node(char *name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].num_links = 0;
    num_nodes++;
}

void add_link(int node1_index, int node2_index, char *name) {
    if (num_links >= MAX_LINKS) {
        printf("Error: Maximum number of links reached.\n");
        exit(1);
    }
    strcpy(links[num_links].name, name);
    links[num_links].node_index[0] = node1_index;
    links[num_links].node_index[1] = node2_index;
    num_links++;
}

void print_node(int index) {
    printf("Node: %s\n", nodes[index].name);
    printf("Number of links: %d\n", nodes[index].num_links);
    printf("Links:\n");
    for (int i = 0; i < nodes[index].num_links; i++) {
        printf("  %s\n", links[nodes[index].link_index[i]].name);
    }
}

void print_link(int index) {
    printf("Link: %s\n", links[index].name);
    printf("Nodes: %s <-> %s\n", nodes[links[index].node_index[0]].name, nodes[links[index].node_index[1]].name);
}

void print_topology() {
    printf("Network Topology:\n");
    for (int i = 0; i < num_nodes; i++) {
        print_node(i);
    }
    for (int i = 0; i < num_links; i++) {
        print_link(i);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");

    add_link(0, 1, "Link 1");
    add_link(1, 2, "Link 2");
    add_link(2, 3, "Link 3");

    print_topology();

    return 0;
}