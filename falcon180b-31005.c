//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 500

typedef struct {
    char name[20];
    int type;
} Node;

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes, num_edges;

void read_nodes() {
    FILE *fp = fopen("nodes.txt", "r");
    if (fp == NULL) {
        printf("Error opening nodes file\n");
        exit(1);
    }

    char line[80];
    while (fgets(line, sizeof(line), fp)) {
        char *token = strtok(line, " ");
        int i = 0;
        while (i < MAX_NODES && token!= NULL) {
            strcpy(nodes[i].name, token);
            nodes[i].type = 0;
            i++;
            token = strtok(NULL, " ");
        }
        num_nodes = i;
    }

    fclose(fp);
}

void read_edges() {
    FILE *fp = fopen("edges.txt", "r");
    if (fp == NULL) {
        printf("Error opening edges file\n");
        exit(1);
    }

    char line[80];
    while (fgets(line, sizeof(line), fp)) {
        char *token = strtok(line, " ");
        int i = 0;
        while (i < MAX_EDGES && token!= NULL) {
            edges[i].from = atoi(token);
            edges[i].to = atoi(strtok(NULL, " "));
            edges[i].weight = atoi(strtok(NULL, " "));
            i++;
        }
        num_edges = i;
    }

    fclose(fp);
}

void print_nodes() {
    int i;
    for (i = 0; i < num_nodes; i++) {
        printf("%s\n", nodes[i].name);
    }
}

void print_edges() {
    int i;
    for (i = 0; i < num_edges; i++) {
        printf("%d %d %d\n", edges[i].from, edges[i].to, edges[i].weight);
    }
}

int main() {
    read_nodes();
    read_edges();

    printf("Nodes:\n");
    print_nodes();

    printf("\nEdges:\n");
    print_edges();

    return 0;
}