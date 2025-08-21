//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_LINKS 100

struct Node {
    char name[10];
    int id;
};

struct Link {
    int from;
    int to;
};

int num_nodes = 0;
int num_links = 0;

struct Node nodes[MAX_NODES];
struct Link links[MAX_LINKS];

void add_node(char *name, int id) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = id;
    num_nodes++;
}

void add_link(int from, int to) {
    if (num_links >= MAX_LINKS) {
        printf("Error: Maximum number of links reached.\n");
        exit(1);
    }
    links[num_links].from = from;
    links[num_links].to = to;
    num_links++;
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d. %s\n", nodes[i].id, nodes[i].name);
    }
}

void print_links() {
    printf("Links:\n");
    for (int i = 0; i < num_links; i++) {
        printf("From %d to %d\n", links[i].from, links[i].to);
    }
}

int main() {
    add_node("Node 1", 1);
    add_node("Node 2", 2);
    add_node("Node 3", 3);
    add_node("Node 4", 4);
    add_node("Node 5", 5);

    add_link(1, 2);
    add_link(2, 3);
    add_link(3, 4);
    add_link(4, 5);

    print_nodes();
    print_links();

    return 0;
}