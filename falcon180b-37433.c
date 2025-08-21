//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>

#define MAX_NODES 100
#define MAX_LINKS 200

typedef struct {
    char name[20];
    int id;
    int num_links;
    bool visited;
} Node;

typedef struct {
    int src_id;
    int dest_id;
    int weight;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];
int num_nodes = 0;
int num_links = 0;

void add_node(char* name, int id) {
    assert(num_nodes < MAX_NODES);
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = id;
    nodes[num_nodes].num_links = 0;
    nodes[num_nodes].visited = false;
    num_nodes++;
}

void add_link(int src_id, int dest_id, int weight) {
    assert(num_links < MAX_LINKS);
    links[num_links].src_id = src_id;
    links[num_links].dest_id = dest_id;
    links[num_links].weight = weight;
    num_links++;
}

void print_node(Node node) {
    printf("Node %d: %s\n", node.id, node.name);
}

void print_link(Link link) {
    printf("Link %d -> %d with weight %d\n", link.src_id, link.dest_id, link.weight);
}

void print_network_topology() {
    for (int i = 0; i < num_nodes; i++) {
        if (!nodes[i].visited) {
            printf("Node %d: %s\n", nodes[i].id, nodes[i].name);
            nodes[i].visited = true;
            for (int j = 0; j < num_links; j++) {
                if (links[j].src_id == i) {
                    print_link(links[j]);
                }
            }
        }
    }
}

int main() {
    add_node("Node 1", 1);
    add_node("Node 2", 2);
    add_node("Node 3", 3);
    add_node("Node 4", 4);
    add_node("Node 5", 5);

    add_link(1, 2, 10);
    add_link(2, 3, 20);
    add_link(3, 4, 30);
    add_link(4, 5, 40);

    print_network_topology();

    return 0;
}