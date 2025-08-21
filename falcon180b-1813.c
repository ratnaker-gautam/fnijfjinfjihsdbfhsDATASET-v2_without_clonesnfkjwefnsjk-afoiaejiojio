//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

#define MAX_NODES 1000
#define MAX_EDGES 2000

typedef struct Node {
    int id;
    int degree;
    bool visited;
    struct Node* neighbors[MAX_EDGES];
} Node;

typedef struct Edge {
    int weight;
    Node* node1;
    Node* node2;
} Edge;

void add_edge(Node* node1, Node* node2, int weight) {
    Edge* edge = (Edge*)malloc(sizeof(Edge));
    edge->weight = weight;
    edge->node1 = node1;
    edge->node2 = node2;
    node1->neighbors[node1->degree] = edge->node2;
    node2->neighbors[node2->degree] = edge->node1;
    node1->degree++;
    node2->degree++;
}

void generate_graph(Node* nodes, int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        nodes[i].id = i;
        nodes[i].degree = 0;
        nodes[i].visited = false;
        for (int j = 0; j < MAX_EDGES; j++) {
            nodes[i].neighbors[j] = NULL;
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int weight = rand() % 100;
            add_edge(nodes + i, nodes + j, weight);
        }
    }
}

void print_graph(Node* nodes, int n) {
    for (int i = 0; i < n; i++) {
        printf("Node %d: ", nodes[i].id);
        for (int j = 0; j < nodes[i].degree; j++) {
            printf("%d ", nodes[i].neighbors[j]->id);
        }
        printf("\n");
    }
}

void dfs(Node* node) {
    node->visited = true;
    printf("%d ", node->id);
    for (int i = 0; i < node->degree; i++) {
        if (node->neighbors[i]!= NULL &&!node->neighbors[i]->visited) {
            dfs(node->neighbors[i]);
        }
    }
}

int main() {
    Node nodes[MAX_NODES];
    int n = rand() % MAX_NODES + 1;
    generate_graph(nodes, n);
    printf("Graph:\n");
    print_graph(nodes, n);
    printf("\n");
    dfs(nodes);
    return 0;
}