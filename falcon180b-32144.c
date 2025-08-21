//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_LINKS 200
#define MAX_LINE_LENGTH 100

typedef struct {
    char name[MAX_LINE_LENGTH];
    int node_number;
    int connected_to[MAX_NODES];
    int num_connections;
} Node;

typedef struct {
    int node1;
    int node2;
    int link_number;
} Link;

Node nodes[MAX_NODES];
Link links[MAX_LINKS];
int num_nodes = 0;
int num_links = 0;

void add_node(char *name) {
    if (num_nodes >= MAX_NODES) {
        printf("Error: Maximum number of nodes reached.\n");
        exit(1);
    }
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].node_number = num_nodes;
    nodes[num_nodes].num_connections = 0;
    num_nodes++;
}

int get_node_number(char *name) {
    for (int i = 0; i < num_nodes; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            return nodes[i].node_number;
        }
    }
    add_node(name);
    return num_nodes - 1;
}

void add_link(int node1, int node2) {
    if (num_links >= MAX_LINKS) {
        printf("Error: Maximum number of links reached.\n");
        exit(1);
    }
    links[num_links].node1 = node1;
    links[num_links].node2 = node2;
    links[num_links].link_number = num_links;
    num_links++;
}

void print_node_info(int node_number) {
    printf("Node %d: %s\n", node_number, nodes[node_number].name);
    printf("Connections: ");
    for (int i = 0; i < nodes[node_number].num_connections; i++) {
        printf("%d ", nodes[node_number].connected_to[i]);
    }
    printf("\n");
}

void print_link_info(int link_number) {
    printf("Link %d: %d - %d\n", link_number, links[link_number].node1, links[link_number].node2);
}

int main() {
    // Read input from file or user
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        int node1 = get_node_number(line);
        int node2 = get_node_number(line);
        add_link(node1, node2);
    }
    fclose(input_file);

    // Print node and link information
    for (int i = 0; i < num_nodes; i++) {
        print_node_info(i);
    }
    for (int i = 0; i < num_links; i++) {
        print_link_info(i);
    }

    return 0;
}