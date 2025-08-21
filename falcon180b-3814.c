//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000
#define MAX_LINE_LENGTH 1000

typedef struct {
    int id;
    char name[MAX_LINE_LENGTH];
} Node;

typedef struct {
    int src_id;
    int dest_id;
    int weight;
} Edge;

int num_nodes = 0;
int num_edges = 0;
Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];

void read_nodes(FILE *file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (line[0] == '#') {
            continue;
        }
        Node node;
        strcpy(node.name, line);
        node.id = num_nodes;
        num_nodes++;
        nodes[node.id] = node;
    }
}

void read_edges(FILE *file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (line[0] == '#') {
            continue;
        }
        char *token = strtok(line, ",");
        int src_id = atoi(token);
        token = strtok(NULL, ",");
        int dest_id = atoi(token);
        token = strtok(NULL, ",");
        int weight = atoi(token);
        Edge edge;
        edge.src_id = src_id;
        edge.dest_id = dest_id;
        edge.weight = weight;
        edges[num_edges] = edge;
        num_edges++;
    }
}

void print_nodes() {
    printf("Nodes:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d: %s\n", i, nodes[i].name);
    }
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d (%d)\n", edges[i].src_id, edges[i].dest_id, edges[i].weight);
    }
}

int main() {
    FILE *file = fopen("network.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }
    read_nodes(file);
    read_edges(file);
    fclose(file);
    print_nodes();
    print_edges();
    return 0;
}