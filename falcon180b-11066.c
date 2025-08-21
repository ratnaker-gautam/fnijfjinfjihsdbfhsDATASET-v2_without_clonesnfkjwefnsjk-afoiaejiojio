//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_LINKS 200

struct Node {
    char name[10];
    int index;
};

struct Link {
    int src_index;
    int dest_index;
};

int num_nodes = 0;
struct Node nodes[MAX_NODES];

int num_links = 0;
struct Link links[MAX_LINKS];

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].index = num_nodes;
    num_nodes++;
}

int get_node_index(char* name) {
    int i;
    for (i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return nodes[i].index;
        }
    }
    return -1;
}

void add_link(int src_index, int dest_index) {
    links[num_links].src_index = src_index;
    links[num_links].dest_index = dest_index;
    num_links++;
}

void print_nodes() {
    int i;
    for (i = 0; i < num_nodes; i++) {
        printf("%d. %s\n", i, nodes[i].name);
    }
}

void print_links() {
    int i;
    for (i = 0; i < num_links; i++) {
        printf("%d -> %d\n", links[i].src_index, links[i].dest_index);
    }
}

int main() {
    add_node("Node1");
    add_node("Node2");
    add_node("Node3");
    add_node("Node4");

    add_link(0, 1);
    add_link(1, 2);
    add_link(2, 0);
    add_link(2, 3);

    print_nodes();
    print_links();

    return 0;
}