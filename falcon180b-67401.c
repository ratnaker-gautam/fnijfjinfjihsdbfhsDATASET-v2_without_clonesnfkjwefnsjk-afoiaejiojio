//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct {
    int id;
    char name[20];
    bool visited;
} Node;

typedef struct {
    int src;
    int dest;
    int weight;
} Edge;

Node nodes[MAX_NODES];
Edge edges[MAX_EDGES];
int num_nodes = 0, num_edges = 0;

void add_node(int id, char* name) {
    nodes[num_nodes].id = id;
    strcpy(nodes[num_nodes].name, name);
    nodes[num_nodes].visited = false;
    num_nodes++;
}

void add_edge(int src, int dest, int weight) {
    edges[num_edges].src = src;
    edges[num_edges].dest = dest;
    edges[num_edges].weight = weight;
    num_edges++;
}

void print_node(Node node) {
    printf("ID: %d, Name: %s, Visited: %s\n", node.id, node.name, node.visited? "Yes" : "No");
}

void print_edge(Edge edge) {
    printf("Src: %d, Dest: %d, Weight: %d\n", edge.src, edge.dest, edge.weight);
}

void print_adjacency_list() {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d:\n", i+1);
        for (int j = 0; j < num_edges; j++) {
            if (edges[j].src == i+1) {
                print_edge(edges[j]);
            }
        }
    }
}

void dfs(int start) {
    nodes[start-1].visited = true;
    printf("Visiting node %d: %s\n", start, nodes[start-1].name);
    for (int i = 0; i < num_edges; i++) {
        if (edges[i].src == start &&!nodes[edges[i].dest-1].visited) {
            nodes[edges[i].dest-1].visited = true;
            dfs(edges[i].dest);
        }
    }
}

int main() {
    add_node(1, "Node 1");
    add_node(2, "Node 2");
    add_node(3, "Node 3");
    add_node(4, "Node 4");

    add_edge(1, 2, 5);
    add_edge(1, 3, 2);
    add_edge(2, 3, 3);
    add_edge(3, 4, 4);

    print_adjacency_list();

    dfs(1);

    return 0;
}