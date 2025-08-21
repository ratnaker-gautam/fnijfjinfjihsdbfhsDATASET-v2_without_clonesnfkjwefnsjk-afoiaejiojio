//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_NODES 100
#define MAX_LINKS 100

// Define structure for nodes
typedef struct node {
    int id;
    char name[20];
    int x, y;
} Node;

// Define structure for links
typedef struct link {
    int id;
    int from, to;
} Link;

// Define global variables
Node nodes[MAX_NODES];
Link links[MAX_LINKS];
int num_nodes = 0, num_links = 0;

// Function to add a node
void add_node(int id, char* name, int x, int y) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].x = x;
    nodes[num_nodes].y = y;
    num_nodes++;
}

// Function to add a link
void add_link(int id, int from, int to) {
    links[num_links].id = id;
    links[num_links].from = from;
    links[num_links].to = to;
    num_links++;
}

// Function to print the network topology
void print_topology() {
    printf("Network Topology:\n");
    for(int i=0; i<num_nodes; i++) {
        printf("Node %d: %s (%d,%d)\n", nodes[i].id, nodes[i].name, nodes[i].x, nodes[i].y);
    }
    printf("\n");
    for(int i=0; i<num_links; i++) {
        printf("Link %d: (%d,%d) -> (%d,%d)\n", links[i].id, nodes[links[i].from].x, nodes[links[i].from].y, nodes[links[i].to].x, nodes[links[i].to].y);
    }
}

// Main function
int main() {
    // Add nodes
    add_node(1, "Node 1", 0, 0);
    add_node(2, "Node 2", 100, 0);
    add_node(3, "Node 3", 200, 0);
    add_node(4, "Node 4", 300, 0);

    // Add links
    add_link(1, 1, 2);
    add_link(2, 2, 3);
    add_link(3, 3, 4);

    print_topology();

    return 0;
}