//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 1000

typedef struct {
    int id;
    char name[50];
    int num_links;
    int links[MAX_LINKS];
} Node;

typedef struct {
    int src_node;
    int dest_node;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];

int num_nodes = 0;
int num_links = 0;

void add_node(int id, char* name) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    num_nodes++;
}

void add_link(int src_node, int dest_node) {
    links[num_links].src_node = src_node;
    links[num_links].dest_node = dest_node;
    nodes[src_node].num_links++;
    nodes[dest_node].num_links++;
    num_links++;
}

void print_node(int i) {
    printf("Node %d: %s\n", nodes[i].id, nodes[i].name);
    printf("Num Links: %d\n", nodes[i].num_links);
    for (int j = 0; j < nodes[i].num_links; j++) {
        printf("Link %d: %d\n", j, links[nodes[i].links[j]].src_node);
    }
}

int main() {
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_link(1, 2);
    add_link(2, 3);
    add_link(3, 1);

    print_node(0);
    print_node(1);
    print_node(2);

    return 0;
}