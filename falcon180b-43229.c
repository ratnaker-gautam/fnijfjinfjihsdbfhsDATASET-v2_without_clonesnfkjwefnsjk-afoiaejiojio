//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 100

typedef struct {
    char name[10];
    int id;
    int connections[MAX_LINKS];
    int num_connections;
} Node;

typedef struct {
    int node1_id;
    int node2_id;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];

int num_nodes = 0;
int num_links = 0;

void add_node(char* name) {
    nodes[num_nodes].id = num_nodes;
    strcpy(nodes[num_nodes].name, name);
    num_nodes++;
}

int get_node_id(char* name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return nodes[i].id;
        }
    }
    add_node(name);
    return num_nodes - 1;
}

void add_link(int node1_id, int node2_id) {
    links[num_links].node1_id = node1_id;
    links[num_links].node2_id = node2_id;
    nodes[node1_id].connections[nodes[node1_id].num_connections++] = num_links;
    nodes[node2_id].connections[nodes[node2_id].num_connections++] = num_links;
    num_links++;
}

int main() {
    add_node("Alice");
    add_node("Bob");
    add_node("Charlie");
    add_node("Dave");

    add_link(0, 1);
    add_link(1, 2);
    add_link(2, 3);

    for (int i = 0; i < num_nodes; i++) {
        printf("Node %s (%d) has %d connections:\n", nodes[i].name, i, nodes[i].num_connections);
        for (int j = 0; j < nodes[i].num_connections; j++) {
            int link_id = nodes[i].connections[j];
            int node1_id = links[link_id].node1_id;
            int node2_id = links[link_id].node2_id;
            printf(" - %s (%d) <-> %s (%d)\n", nodes[node1_id].name, node1_id, nodes[node2_id].name, node2_id);
        }
    }

    return 0;
}