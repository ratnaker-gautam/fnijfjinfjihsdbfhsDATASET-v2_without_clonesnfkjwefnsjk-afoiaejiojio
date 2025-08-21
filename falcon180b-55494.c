//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define MAX_LINE 100

typedef struct {
    char name[MAX_LINE];
    int id;
    bool visited;
} Node;

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_edges = 0;
int num_nodes = 0;

void add_node(char *name) {
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].id = num_nodes;
    nodes[num_nodes].visited = false;
    num_nodes++;
}

void add_edge(int from, int to, int weight) {
    edges[num_edges].from = from;
    edges[num_edges].to = to;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_graph() {
    printf("Graph:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("%d. %s\n", i, nodes[i].name);
    }
    printf("\n");
}

void print_edges() {
    printf("Edges:\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%d -> %d (weight %d)\n", edges[i].from, edges[i].to, edges[i].weight);
    }
    printf("\n");
}

void dfs(int start) {
    nodes[start].visited = true;
    printf("%s ", nodes[start].name);

    for (int i = 0; i < num_edges; i++) {
        if (edges[i].from == start &&!nodes[edges[i].to].visited) {
            printf(" -> %s", nodes[edges[i].to].name);
            dfs(edges[i].to);
        }
    }
}

int main() {
    add_node("New York");
    add_node("Los Angeles");
    add_node("Chicago");
    add_node("Houston");
    add_node("Philadelphia");

    add_edge(0, 1, 5);
    add_edge(0, 2, 3);
    add_edge(1, 3, 7);
    add_edge(2, 4, 4);

    print_graph();
    print_edges();

    dfs(0);

    return 0;
}