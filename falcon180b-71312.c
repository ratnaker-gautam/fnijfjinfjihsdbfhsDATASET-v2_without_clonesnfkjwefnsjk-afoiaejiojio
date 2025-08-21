//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_LINKS 200

struct node {
    char name[50];
    int id;
};

struct link {
    int from_node_id;
    int to_node_id;
    int cost;
};

struct node nodes[MAX_NODES];
struct link links[MAX_LINKS];
int num_nodes = 0;
int num_links = 0;

void add_node(char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        return;
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

int find_node(char* name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_link(int from_node_id, int to_node_id, int cost) {
    if (num_links >= MAX_LINKS) {
        printf("Error: Maximum number of links reached.\n");
        return;
    }
    links[num_links].from_node_id = from_node_id;
    links[num_links].to_node_id = to_node_id;
    links[num_links].cost = cost;
    num_links++;
}

void print_links() {
    for (int i = 0; i < num_links; i++) {
        printf("Link %d: %s -> %s, cost: %d\n", i+1, nodes[links[i].from_node_id].name, nodes[links[i].to_node_id].name, links[i].cost);
    }
}

int main() {
    add_node("Node A");
    add_node("Node B");
    add_node("Node C");
    add_node("Node D");
    add_node("Node E");

    add_link(0, 1, 10);
    add_link(0, 2, 20);
    add_link(1, 3, 30);
    add_link(2, 3, 40);
    add_link(2, 4, 50);

    print_links();

    return 0;
}