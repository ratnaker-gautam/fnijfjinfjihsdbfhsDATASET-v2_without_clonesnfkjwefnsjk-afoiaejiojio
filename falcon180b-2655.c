//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_LINKS 100

typedef struct {
    int id;
    char name[20];
    int x;
    int y;
} Node;

Node nodes[MAX_NODES];

int num_nodes = 0;

void add_node(char *name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        return;
    }

    Node *new_node = &nodes[num_nodes];

    strcpy(new_node->name, name);
    new_node->id = num_nodes;
    new_node->x = 0;
    new_node->y = 0;

    num_nodes++;
}

void add_link(int node1_id, int node2_id) {
    Node *node1 = &nodes[node1_id];
    Node *node2 = &nodes[node2_id];

    node1->y = node2->y + 50;
    node2->x = node1->x + 50;
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("[%d] %s (%d, %d)\n", nodes[i].id, nodes[i].name, nodes[i].x, nodes[i].y);
    }
}

void print_links() {
    for (int i = 0; i < num_nodes; i++) {
        for (int j = i + 1; j < num_nodes; j++) {
            if (nodes[i].y == nodes[j].y && nodes[i].x == nodes[j].x) {
                printf("Link between %s and %s\n", nodes[i].name, nodes[j].name);
            }
        }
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