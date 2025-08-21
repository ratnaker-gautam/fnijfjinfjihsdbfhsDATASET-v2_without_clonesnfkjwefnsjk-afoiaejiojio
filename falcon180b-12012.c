//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_LINE 80

typedef struct {
    char name[MAX_LINE];
    int id;
} Node;

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0;
int num_edges = 0;

void read_nodes() {
    FILE *fp;
    char line[MAX_LINE];
    int i = 0;

    fp = fopen("nodes.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open nodes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE, fp)!= NULL) {
        if (i >= MAX_NODES) {
            printf("Error: Too many nodes specified.\n");
            exit(1);
        }
        strcpy(nodes[i].name, line);
        nodes[i].id = i;
        i++;
    }

    fclose(fp);
    num_nodes = i;
}

void read_edges() {
    FILE *fp;
    char line[MAX_LINE];
    int i = 0;

    fp = fopen("edges.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open edges file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE, fp)!= NULL) {
        if (i >= MAX_EDGES) {
            printf("Error: Too many edges specified.\n");
            exit(1);
        }
        sscanf(line, "%d %d %d", &edges[i].from, &edges[i].to, &edges[i].weight);
        i++;
    }

    fclose(fp);
    num_edges = i;
}

void map_nodes() {
    int i;

    for (i = 0; i < num_nodes; i++) {
        printf("%s - %d\n", nodes[i].name, nodes[i].id);
    }
}

void map_edges() {
    int i;

    for (i = 0; i < num_edges; i++) {
        printf("%d -- %d (%d)\n", edges[i].from, edges[i].to, edges[i].weight);
    }
}

int main() {
    read_nodes();
    read_edges();

    map_nodes();
    map_edges();

    return 0;
}