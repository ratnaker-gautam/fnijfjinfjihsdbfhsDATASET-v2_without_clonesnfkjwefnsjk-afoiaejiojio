//LLAMA2-13B DATASET v1.0 Category: Graph representation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Graph structure definition
typedef struct Node {
    int label;    // Node label
    int degree;   // Node degree (number of edges incident on the node)
    struct Node* next; // Next node in the list
} Node;

// Graph representation using adjacency lists
typedef struct Graph {
    Node* nodes; // Array of nodes
    int num_nodes; // Number of nodes in the graph
} Graph;

// Function to create a new graph
Graph* new_graph(int n) {
    Graph* g = (Graph*) malloc(sizeof(Graph));
    g->nodes = (Node*) malloc(n * sizeof(Node));
    g->num_nodes = n;
    return g;
}

// Function to add a node to the graph
void add_node(Graph* g, int label) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    new_node->label = label;
    new_node->degree = 0;
    new_node->next = NULL;
    g->nodes[g->num_nodes] = *new_node;
    g->num_nodes++;
}

// Function to add an edge to the graph
void add_edge(Graph* g, int label1, int label2) {
    int i = 0;
    for (i = 0; i < g->num_nodes; i++) {
        if (g->nodes[i].label == label1) {
            break;
        }
    }
    if (i == g->num_nodes) {
        printf("Node %d not found\n", label1);
        return;
    }
    g->nodes[i].degree++;
    if (g->nodes[i].next == NULL) {
        g->nodes[i].next = (Node*) malloc(sizeof(Node));
        g->nodes[i].next->label = label2;
        g->nodes[i].next->degree = 0;
        g->nodes[i].next->next = NULL;
    } else {
        g->nodes[i].next->next = (Node*) malloc(sizeof(Node));
        g->nodes[i].next->next->label = label2;
        g->nodes[i].next->next->degree = 0;
        g->nodes[i].next->next->next = NULL;
    }
}

// Function to print the graph
void print_graph(Graph* g) {
    int i = 0;
    for (i = 0; i < g->num_nodes; i++) {
        printf("%d: ", g->nodes[i].label);
        if (g->nodes[i].degree > 0) {
            printf("(degree: %d)\n", g->nodes[i].degree);
        } else {
            printf("\n");
        }
    }
}

int main() {
    Graph* g = new_graph(6);
    add_node(g, 1);
    add_node(g, 2);
    add_node(g, 3);
    add_node(g, 4);
    add_edge(g, 1, 2);
    add_edge(g, 2, 3);
    add_edge(g, 3, 4);
    print_graph(g);
    return 0;
}