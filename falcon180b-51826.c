//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_LINKS 500

typedef struct {
    char name[20];
    int id;
} Node;

typedef struct {
    int src_id;
    int dest_id;
    int cost;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];

int num_nodes = 0;
int num_links = 0;

void add_node(char *name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

int get_node_id(char *name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return nodes[i].id;
        }
    }
    return -1;
}

void add_link(int src_id, int dest_id, int cost) {
    links[num_links].src_id = src_id;
    links[num_links].dest_id = dest_id;
    links[num_links].cost = cost;
    num_links++;
}

void print_links() {
    for (int i = 0; i < num_links; i++) {
        printf("%d -> %d : %d\n", links[i].src_id, links[i].dest_id, links[i].cost);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");

    add_link(0, 1, 10);
    add_link(0, 2, 5);
    add_link(1, 3, 15);
    add_link(2, 1, 20);
    add_link(2, 3, 30);
    add_link(3, 4, 25);

    print_links();

    return 0;
}