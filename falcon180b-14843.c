//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NODES 100
#define MAX_LINKS 200

typedef struct {
    char name[20];
    int id;
    int x, y;
} Node;

typedef struct {
    int start_node_id;
    int end_node_id;
    int link_id;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];

int num_nodes = 0;
int num_links = 0;

void add_node(char* name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].x = rand() % 1000;
    nodes[num_nodes].y = rand() % 1000;
    num_nodes++;
}

void add_link(int start_node_id, int end_node_id) {
    links[num_links].start_node_id = start_node_id;
    links[num_links].end_node_id = end_node_id;
    links[num_links].link_id = num_links;
    num_links++;
}

void print_nodes() {
    printf("Nodes:\n");
    for(int i = 0; i < num_nodes; i++) {
        printf("%s (%d) (%d, %d)\n", nodes[i].name, i, nodes[i].x, nodes[i].y);
    }
}

void print_links() {
    printf("Links:\n");
    for(int i = 0; i < num_links; i++) {
        printf("(%d, %d)\n", links[i].start_node_id, links[i].end_node_id);
    }
}

int main() {
    add_node("Node 1");
    add_node("Node 2");
    add_node("Node 3");
    add_node("Node 4");
    add_node("Node 5");

    add_link(0, 1);
    add_link(1, 2);
    add_link(2, 3);
    add_link(3, 4);

    print_nodes();
    print_links();

    return 0;
}