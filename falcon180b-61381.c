//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 200
#define MAX_NAME_LENGTH 20

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
} node_t;

typedef struct {
    int src_id;
    int dest_id;
    int weight;
} link_t;

node_t nodes[MAX_NODES];
link_t links[MAX_LINKS];

int num_nodes = 0;
int num_links = 0;

void add_node(int id, char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    num_nodes++;
}

void add_link(int src_id, int dest_id, int weight) {
    if (num_links >= MAX_LINKS) {
        printf("Error: Maximum number of links reached.\n");
        exit(1);
    }
    links[num_links].src_id = src_id;
    links[num_links].dest_id = dest_id;
    links[num_links].weight = weight;
    num_links++;
}

int find_node_index(int id) {
    for (int i = 0; i < num_nodes; i++) {
        if (nodes[i].id == id) {
            return i;
        }
    }
    return -1;
}

void print_links() {
    for (int i = 0; i < num_links; i++) {
        int src_index = find_node_index(links[i].src_id);
        int dest_index = find_node_index(links[i].dest_id);
        printf("%d -> %d (%d)\n", src_index, dest_index, links[i].weight);
    }
}

int main() {
    // Example usage
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_link(1, 2, 10);
    add_link(2, 3, 20);
    print_links();
    return 0;
}