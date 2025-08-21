//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 1000
#define MAX_LINKS 10000

typedef struct {
    int id;
    char name[20];
} Node;

typedef struct {
    int source;
    int destination;
    char type[20];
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

void add_link(int source, int destination, char* type) {
    links[num_links].source = source;
    links[num_links].destination = destination;
    strcpy(links[num_links].type, type);
    num_links++;
}

int main() {
    // Example usage
    add_node(1, "Switch 1");
    add_node(2, "Switch 2");
    add_node(3, "Server 1");
    add_node(4, "Server 2");

    add_link(1, 2, "Ethernet");
    add_link(2, 3, "Ethernet");
    add_link(3, 4, "Ethernet");
    add_link(4, 1, "Ethernet");

    return 0;
}