//MISTRAL-7B DATASET v1.0 Category: Network Topology Mapper ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_LINE_LENGTH 100

typedef struct {
    int node;
    struct node_t *next;
} edge_t;

typedef struct {
    int id;
    edge_t *edges;
} node_t;

node_t nodes[MAX_NODES];
int num_nodes;

void parse_config_file(char *filename) {
    FILE *file = fopen(filename, "r");
    char line[MAX_LINE_LENGTH];
    char *token;
    int node1, node2;

    if (file == NULL) {
        fprintf(stderr, "Error: Unable to open configuration file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        token = strtok(line, " ");
        node1 = atoi(token);
        token = strtok(NULL, " ");
        node2 = atoi(token);

        add_edge(node1, node2);
    }

    fclose(file);
}

void add_edge(int node1, int node2) {
    edge_t *new_edge;

    new_edge = (edge_t *) malloc(sizeof(edge_t));
    new_edge->node = node2;
    new_edge->next = nodes[node1].edges;
    nodes[node1].edges = new_edge;

    // Add symmetric edge if not already present
    add_edge(node2, node1);

    num_nodes++;
}

void print_graph() {
    int i;
    edge_t *edge;

    for (i = 0; i < num_nodes; i++) {
        printf("%d: ", nodes[i].id);
        for (edge = nodes[i].edges; edge != NULL; edge = edge->next) {
            printf("%d ", edge->node);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <config_file>\n", argv[0]);
        exit(1);
    }

    parse_config_file(argv[1]);
    print_graph();

    return 0;
}