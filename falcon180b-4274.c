//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: light-weight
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
    int source_id;
    int dest_id;
    int cost;
} Link;

void add_node(Node *nodes, int count, char *name) {
    if (count >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }
    strcpy(nodes[count].name, name);
    nodes[count].id = count;
    count++;
}

void add_link(Link *links, int count, int source_id, int dest_id, int cost) {
    if (count >= MAX_LINKS) {
        printf("Error: Maximum number of links reached.\n");
        exit(1);
    }
    links[count].source_id = source_id;
    links[count].dest_id = dest_id;
    links[count].cost = cost;
    count++;
}

void print_nodes(Node *nodes, int count) {
    printf("Nodes:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", nodes[i].id, nodes[i].name);
    }
}

void print_links(Link *links, int count) {
    printf("\nLinks:\n");
    for (int i = 0; i < count; i++) {
        printf("%d -> %d (%d)\n", links[i].source_id, links[i].dest_id, links[i].cost);
    }
}

int main() {
    Node nodes[MAX_NODES];
    Link links[MAX_LINKS];
    int node_count = 0;
    int link_count = 0;

    add_node(nodes, node_count, "Node 1");
    add_node(nodes, node_count, "Node 2");
    add_node(nodes, node_count, "Node 3");
    add_node(nodes, node_count, "Node 4");

    add_link(links, link_count, 0, 1, 10);
    add_link(links, link_count, 1, 2, 20);
    add_link(links, link_count, 2, 3, 30);

    print_nodes(nodes, node_count);
    print_links(links, link_count);

    return 0;
}