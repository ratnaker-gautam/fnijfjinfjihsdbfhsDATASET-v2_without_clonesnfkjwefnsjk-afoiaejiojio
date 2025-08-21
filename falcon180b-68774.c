//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINKS 1000
#define MAX_LINK_LENGTH 100
#define NODE_NAME_LENGTH 20
#define LINK_NAME_LENGTH 20

typedef struct {
    char name[NODE_NAME_LENGTH];
    int id;
} Node;

typedef struct {
    char name[LINK_NAME_LENGTH];
    int source_id;
    int destination_id;
    int length;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];
int num_nodes, num_links;

void add_node(char* name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: max number of nodes reached.\n");
        exit(1);
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    num_nodes++;
}

void add_link(char* name, int source_id, int destination_id, int length) {
    if (num_links >= MAX_LINKS) {
        printf("Error: max number of links reached.\n");
        exit(1);
    }
    strcpy(links[num_links].name, name);
    links[num_links].source_id = source_id;
    links[num_links].destination_id = destination_id;
    links[num_links].length = length;
    num_links++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d. %s\n", i, nodes[i].name);
    }
}

void print_links() {
    printf("\nLinks:\n");
    for (int i = 0; i < num_links; i++) {
        printf("%s: %d -> %d (%d)\n", links[i].name, links[i].source_id, links[i].destination_id, links[i].length);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");
    add_link("Link 1", 0, 1, 10);
    add_link("Link 2", 1, 2, 20);
    add_link("Link 3", 2, 3, 30);
    add_link("Link 4", 3, 0, 40);
    print_nodes();
    print_links();
    return 0;
}