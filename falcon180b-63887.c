//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 1000

typedef struct {
    char name[20];
    int id;
} Node;

typedef struct {
    Node* node1;
    Node* node2;
    int weight;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];

int num_nodes = 0;
int num_links = 0;

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

int get_node_id(char* name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return nodes[i].id;
        }
    }
    return -1;
}

void add_link(int node1_id, int node2_id, int weight) {
    links[num_links].node1 = &nodes[node1_id];
    links[num_links].node2 = &nodes[node2_id];
    links[num_links].weight = weight;
    num_links++;
}

void print_links() {
    for (int i = 0; i < num_links; i++) {
        printf("%d -> %d (%d)\n", links[i].node1->id, links[i].node2->id, links[i].weight);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");

    add_link(0, 1, 10);
    add_link(1, 2, 20);

    print_links();

    return 0;
}