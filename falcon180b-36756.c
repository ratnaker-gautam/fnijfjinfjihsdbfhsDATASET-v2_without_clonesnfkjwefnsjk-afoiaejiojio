//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define INF 9999

typedef struct {
    int node;
    int weight;
    struct edge* next;
} Edge;

typedef struct {
    int id;
    char name[50];
    int num_edges;
    Edge* edges;
} Node;

typedef struct {
    int num_nodes;
    Node nodes[MAX_NODES];
} Graph;

void add_node(Graph* graph) {
    int id = graph->num_nodes;
    printf("Enter node name: ");
    scanf("%s", &graph->nodes[id].name);
    graph->nodes[id].id = id;
    graph->nodes[id].num_edges = 0;
    graph->num_nodes++;
}

void add_edge(Graph* graph, int node1, int node2, int weight) {
    Edge* edge = (Edge*)malloc(sizeof(Edge));
    edge->node = node2;
    edge->weight = weight;
    edge->next = graph->nodes[node1].edges;
    graph->nodes[node1].edges = edge;
    graph->nodes[node1].num_edges++;
    graph->nodes[node2].num_edges++;
}

void print_graph(Graph* graph) {
    for (int i = 0; i < graph->num_nodes; i++) {
        printf("Node %d: %s\n", i, graph->nodes[i].name);
        printf("Edges: ");
        Edge* edge = graph->nodes[i].edges;
        while (edge!= NULL) {
            printf("%d ", edge->node);
            edge = edge->next;
        }
        printf("\n");
    }
}

int main() {
    Graph graph;
    graph.num_nodes = 0;
    int choice;
    while (1) {
        printf("1. Add node\n2. Add edge\n3. Print graph\n4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            add_node(&graph);
            break;
        case 2:
            int node1, node2, weight;
            printf("Enter node 1: ");
            scanf("%d", &node1);
            printf("Enter node 2: ");
            scanf("%d", &node2);
            printf("Enter weight: ");
            scanf("%d", &weight);
            add_edge(&graph, node1, node2, weight);
            break;
        case 3:
            print_graph(&graph);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }
    return 0;
}