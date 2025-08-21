//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 500

typedef struct {
    int id;
    char name[50];
    int links;
} Node;

typedef struct {
    int from;
    int to;
    int cost;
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

void add_link(int from, int to, int cost) {
    links[num_links].from = from;
    links[num_links].to = to;
    links[num_links].cost = cost;
    num_links++;
}

void display_nodes() {
    int i;
    for (i = 0; i < num_nodes; i++) {
        printf("%d: %s\n", nodes[i].id, nodes[i].name);
    }
}

void display_links() {
    int i;
    for (i = 0; i < num_links; i++) {
        printf("%d -> %d (%d)\n", links[i].from, links[i].to, links[i].cost);
    }
}

int main() {
    int i;
    char name[50];

    // Add nodes
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_node(4, "Node 4");
    add_node(5, "Node 5");

    // Add links
    add_link(1, 2, 10);
    add_link(1, 3, 5);
    add_link(2, 4, 20);
    add_link(3, 4, 15);
    add_link(4, 5, 30);

    // Display nodes and links
    printf("Nodes:\n");
    display_nodes();
    printf("\nLinks:\n");
    display_links();

    return 0;
}