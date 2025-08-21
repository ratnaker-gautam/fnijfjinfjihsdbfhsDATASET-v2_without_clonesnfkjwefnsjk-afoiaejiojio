//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 100
#define MAX_LINK_LENGTH 10

struct node {
    char name[MAX_LINK_LENGTH];
    int id;
};

struct link {
    struct node *node1;
    struct node *node2;
};

struct node nodes[MAX_NODES];
struct link links[MAX_LINKS];

int num_nodes = 0;
int num_links = 0;

void add_node(char *name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

int find_node(char *name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_link(int node1_id, int node2_id) {
    struct node *node1 = &nodes[node1_id];
    struct node *node2 = &nodes[node2_id];

    struct link *link = &links[num_links];
    link->node1 = node1;
    link->node2 = node2;

    num_links++;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: %s\n", i, nodes[i].name);
    }
}

void print_links() {
    for (int i = 0; i < num_links; i++) {
        printf("Link %d: %s -> %s\n", i, links[i].node1->name, links[i].node2->name);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");

    add_link(0, 1);
    add_link(1, 2);

    print_nodes();
    print_links();

    return 0;
}