//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>
#include <netdb.h>

// Constants
#define MAX_NODES 100
#define MAX_EDGES 1000
#define MAX_BUFFER_SIZE 1024

// Data structures
typedef struct {
    int id;
    char *ip_address;
    int port;
} node;

typedef struct {
    int id;
    int node1_id;
    int node2_id;
    int weight;
} edge;

// Global variables
node nodes[MAX_NODES];
edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

// Functions
void add_node(char *ip_address, int port) {
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].ip_address = ip_address;
    nodes[num_nodes].port = port;
    num_nodes++;
}

void add_edge(int node1_id, int node2_id, int weight) {
    edges[num_edges].id = num_edges;
    edges[num_edges].node1_id = node1_id;
    edges[num_edges].node2_id = node2_id;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_topology() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("  %d: %s:%d\n", nodes[i].id, nodes[i].ip_address, nodes[i].port);
    }

    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("  %d: (%d, %d) %d\n", edges[i].id, edges[i].node1_id, edges[i].node2_id, edges[i].weight);
    }
}

int main(int argc, char **argv) {
    // Parse command line arguments
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Read topology from file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char buffer[MAX_BUFFER_SIZE];
    while (fgets(buffer, MAX_BUFFER_SIZE, fp) != NULL) {
        // Parse node line
        if (strncmp(buffer, "node", 4) == 0) {
            char *ip_address = strtok(buffer + 5, ":");
            char *port = strtok(NULL, ":");
            add_node(ip_address, atoi(port));
        }
        // Parse edge line
        else if (strncmp(buffer, "edge", 4) == 0) {
            char *node1_id = strtok(buffer + 5, ":");
            char *node2_id = strtok(NULL, ":");
            char *weight = strtok(NULL, ":");
            add_edge(atoi(node1_id), atoi(node2_id), atoi(weight));
        }
    }

    fclose(fp);

    // Print topology
    print_topology();

    return 0;
}