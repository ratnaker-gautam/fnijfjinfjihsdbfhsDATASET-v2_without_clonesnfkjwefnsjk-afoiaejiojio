//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_LINKS 200
#define MAX_LINK_NAME_LEN 20
#define MAX_NODE_NAME_LEN 20

typedef struct {
    char name[MAX_NODE_NAME_LEN];
    int id;
} Node;

typedef struct {
    char name[MAX_LINK_NAME_LEN];
    int src_id, dest_id;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];

int num_nodes = 0, num_links = 0;

void add_node(char *name, int id) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        return;
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = id;
    num_nodes++;
}

void add_link(char *name, int src_id, int dest_id) {
    if (num_links >= MAX_LINKS) {
        printf("Error: Maximum number of links reached.\n");
        return;
    }
    strcpy(links[num_links].name, name);
    links[num_links].src_id = src_id;
    links[num_links].dest_id = dest_id;
    num_links++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d: %s\n", nodes[i].id, nodes[i].name);
    }
}

void print_links() {
    printf("Links:\n");
    for (int i = 0; i < num_links; i++) {
        printf("%s: %d -> %d\n", links[i].name, links[i].src_id, links[i].dest_id);
    }
}

int main() {
    add_node("Node 1", 1);
    add_node("Node 2", 2);
    add_node("Node 3", 3);
    add_link("Link 1", 1, 2);
    add_link("Link 2", 2, 3);
    print_nodes();
    print_links();
    return 0;
}