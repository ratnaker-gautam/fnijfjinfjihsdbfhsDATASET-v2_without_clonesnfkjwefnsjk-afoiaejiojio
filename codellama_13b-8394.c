//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: ephemeral
// ephemeral_topology_mapper.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NEIGHBORS 10

struct node {
    char name[10];
    int neighbors[MAX_NEIGHBORS];
    int num_neighbors;
};

struct node nodes[MAX_NODES];

void add_node(char* name, int* neighbors, int num_neighbors) {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        if (strcmp(nodes[i].name, "") == 0) {
            strcpy(nodes[i].name, name);
            nodes[i].num_neighbors = num_neighbors;
            memcpy(nodes[i].neighbors, neighbors, num_neighbors * sizeof(int));
            break;
        }
    }
}

void remove_node(char* name) {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        if (strcmp(nodes[i].name, name) == 0) {
            memset(&nodes[i], 0, sizeof(struct node));
            break;
        }
    }
}

void add_edge(char* from, char* to) {
    int i, j;
    for (i = 0; i < MAX_NODES; i++) {
        if (strcmp(nodes[i].name, from) == 0) {
            for (j = 0; j < MAX_NODES; j++) {
                if (strcmp(nodes[j].name, to) == 0) {
                    nodes[i].neighbors[nodes[i].num_neighbors] = j;
                    nodes[i].num_neighbors++;
                    break;
                }
            }
            break;
        }
    }
}

void remove_edge(char* from, char* to) {
    int i, j;
    for (i = 0; i < MAX_NODES; i++) {
        if (strcmp(nodes[i].name, from) == 0) {
            for (j = 0; j < MAX_NODES; j++) {
                if (strcmp(nodes[j].name, to) == 0) {
                    int index = -1;
                    for (int k = 0; k < nodes[i].num_neighbors; k++) {
                        if (nodes[i].neighbors[k] == j) {
                            index = k;
                            break;
                        }
                    }
                    if (index != -1) {
                        for (int k = index; k < nodes[i].num_neighbors - 1; k++) {
                            nodes[i].neighbors[k] = nodes[i].neighbors[k + 1];
                        }
                        nodes[i].num_neighbors--;
                    }
                    break;
                }
            }
            break;
        }
    }
}

void print_topology() {
    int i, j;
    for (i = 0; i < MAX_NODES; i++) {
        if (strcmp(nodes[i].name, "") != 0) {
            printf("%s -> ", nodes[i].name);
            for (j = 0; j < nodes[i].num_neighbors; j++) {
                printf("%s ", nodes[nodes[i].neighbors[j]].name);
            }
            printf("\n");
        }
    }
}

int main() {
    add_node("A", NULL, 0);
    add_node("B", NULL, 0);
    add_node("C", NULL, 0);
    add_node("D", NULL, 0);
    add_node("E", NULL, 0);

    add_edge("A", "B");
    add_edge("A", "C");
    add_edge("B", "D");
    add_edge("C", "D");
    add_edge("C", "E");
    add_edge("D", "E");

    remove_edge("A", "B");
    remove_edge("C", "D");

    print_topology();

    return 0;
}