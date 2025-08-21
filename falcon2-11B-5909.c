//Falcon2-11B DATASET v1.0 Category: Graph representation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NODES 100
#define MAX_EDGES 100

typedef struct node {
    int id;
    char name[20];
    struct node* children[MAX_EDGES];
} Node;

typedef struct graph {
    Node nodes[MAX_NODES];
    int num_nodes;
    int num_edges;
} Graph;

void add_edge(Graph* graph, int from_node, int to_node) {
    if (from_node < 0 || from_node >= graph->num_nodes || from_node == to_node || to_node < 0 || to_node >= graph->num_nodes) {
        return;
    }
    
    if (graph->nodes[from_node].children[graph->num_edges]!= NULL) {
        return;
    }
    
    graph->nodes[from_node].children[graph->num_edges] = graph->nodes + to_node;
    graph->num_edges++;
}

void add_node(Graph* graph, char* name) {
    if (graph->num_nodes >= MAX_NODES) {
        return;
    }
    
    graph->nodes[graph->num_nodes].id = graph->num_nodes;
    strncpy(graph->nodes[graph->num_nodes].name, name, sizeof(graph->nodes[graph->num_nodes].name));
    graph->num_nodes++;
}

void display_graph(Graph* graph) {
    for (int i = 0; i < graph->num_nodes; i++) {
        printf("%s\n", graph->nodes[i].name);
        
        for (int j = 0; j < graph->num_edges; j++) {
            if (graph->nodes[i].children[j]!= NULL) {
                printf("  -> %s\n", graph->nodes[i].children[j]->name);
            }
        }
    }
}

int main() {
    Graph graph;
    graph.num_nodes = 0;
    graph.num_edges = 0;
    
    add_node(&graph, "A");
    add_node(&graph, "B");
    add_node(&graph, "C");
    add_node(&graph, "D");
    
    add_edge(&graph, 0, 1);
    add_edge(&graph, 1, 2);
    add_edge(&graph, 2, 3);
    add_edge(&graph, 2, 4);
    
    display_graph(&graph);
    
    return 0;
}