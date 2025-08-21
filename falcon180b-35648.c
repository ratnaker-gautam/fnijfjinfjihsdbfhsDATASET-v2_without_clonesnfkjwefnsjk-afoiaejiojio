//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 500
#define MAX_LINK_NAME_SIZE 20
#define MAX_NODE_NAME_SIZE 20

typedef struct {
    char name[MAX_NODE_NAME_SIZE];
    int id;
} node_t;

typedef struct {
    char name[MAX_LINK_NAME_SIZE];
    int start_node_id;
    int end_node_id;
} link_t;

node_t nodes[MAX_NODES];
link_t links[MAX_LINKS];
int num_nodes = 0;
int num_links = 0;

void add_node(char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: maximum number of nodes reached.\n");
        return;
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

void add_link(char* name, int start_node_id, int end_node_id) {
    if (num_links >= MAX_LINKS) {
        printf("Error: maximum number of links reached.\n");
        return;
    }
    strcpy(links[num_links].name, name);
    links[num_links].start_node_id = start_node_id;
    links[num_links].end_node_id = end_node_id;
    num_links++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d. %s\n", i, nodes[i].name);
    }
}

void print_links() {
    printf("Links:\n");
    for (int i = 0; i < num_links; i++) {
        printf("%s: %d -> %d\n", links[i].name, links[i].start_node_id, links[i].end_node_id);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_link("Link 1", 0, 1);
    add_link("Link 2", 1, 2);
    add_link("Link 3", 2, 0);
    print_nodes();
    print_links();
    return 0;
}