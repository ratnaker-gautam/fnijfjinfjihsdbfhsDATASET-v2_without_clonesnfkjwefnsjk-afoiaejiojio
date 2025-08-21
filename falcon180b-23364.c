//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_LINKS 1000
#define MAX_LINK_LENGTH 100

typedef struct {
    char name[MAX_LINK_LENGTH];
    int length;
    int node1;
    int node2;
} link_t;

typedef struct {
    char name[MAX_LINK_LENGTH];
    int num_links;
    int links[MAX_LINKS];
} node_t;

int num_nodes = 0;
node_t nodes[MAX_NODES];
int num_links = 0;
link_t links[MAX_LINKS];

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].num_links = 0;
    num_nodes++;
}

void add_link(int node1, int node2, char* name, int length) {
    strcpy(links[num_links].name, name);
    links[num_links].length = length;
    links[num_links].node1 = node1;
    links[num_links].node2 = node2;
    nodes[node1].num_links++;
    nodes[node2].num_links++;
    num_links++;
}

void print_node(int i) {
    printf("Node %s has %d links:\n", nodes[i].name, nodes[i].num_links);
    for (int j = 0; j < nodes[i].num_links; j++) {
        printf("  Link %s (%d)\n", links[nodes[i].links[j]].name, links[nodes[i].links[j]].length);
    }
}

int main() {
    add_node("Node A");
    add_node("Node B");
    add_node("Node C");
    add_link(0, 1, "Link AB", 10);
    add_link(1, 2, "Link BC", 20);
    add_link(0, 2, "Link AC", 30);

    print_node(0);
    print_node(1);
    print_node(2);

    return 0;
}