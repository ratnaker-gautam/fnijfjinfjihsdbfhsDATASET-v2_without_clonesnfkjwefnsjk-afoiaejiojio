//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 100

typedef struct Node {
    int id;
    char name[20];
} Node;

typedef struct Link {
    int src_id;
    int dest_id;
    int weight;
} Link;

void add_node(Node *nodes, int n, int id, char *name) {
    if (n >= MAX_NODES) {
        printf("Maximum number of nodes reached!\n");
        exit(1);
    }
    nodes[n].id = id;
    strcpy(nodes[n].name, name);
    n++;
}

void add_link(Link *links, int n, int src_id, int dest_id, int weight) {
    if (n >= MAX_LINKS) {
        printf("Maximum number of links reached!\n");
        exit(1);
    }
    links[n].src_id = src_id;
    links[n].dest_id = dest_id;
    links[n].weight = weight;
    n++;
}

void print_nodes(Node *nodes, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d - %s\n", nodes[i].id, nodes[i].name);
    }
}

void print_links(Link *links, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d -> %d (%d)\n", links[i].src_id, links[i].dest_id, links[i].weight);
    }
}

int main() {
    Node nodes[MAX_NODES];
    Link links[MAX_LINKS];

    add_node(nodes, 0, 1, "Node 1");
    add_node(nodes, 1, 2, "Node 2");
    add_node(nodes, 2, 3, "Node 3");
    add_node(nodes, 3, 4, "Node 4");
    add_node(nodes, 4, 5, "Node 5");

    add_link(links, 0, 1, 2, 10);
    add_link(links, 1, 2, 3, 20);
    add_link(links, 2, 3, 4, 30);
    add_link(links, 3, 4, 5, 40);

    print_nodes(nodes, 5);
    print_links(links, 4);

    return 0;
}