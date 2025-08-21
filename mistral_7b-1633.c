//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char data;
    struct Node* next;
} Node;

typedef struct Graph {
    int num_vertices;
    Node** adj_matrix;
} Graph;

Graph* create_graph(int num_vertices) {
    Graph* graph = (Graph*) malloc(sizeof(Graph));
    graph->num_vertices = num_vertices;
    graph->adj_matrix = (Node**) calloc(num_vertices, sizeof(Node*));

    for (int i = 0; i < num_vertices; i++) {
        graph->adj_matrix[i] = NULL;
    }

    return graph;
}

void add_edge(Graph* graph, int src, int dest) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    new_node->data = dest;
    new_node->next = graph->adj_matrix[src];
    graph->adj_matrix[src] = new_node;

    // Adding a bidirectional edge
    new_node = (Node*) malloc(sizeof(Node));
    new_node->data = src;
    new_node->next = graph->adj_matrix[dest];
    graph->adj_matrix[dest] = new_node;
}

void print_adjacency_matrix(Graph* graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        printf("%d: ", i);
        Node* temp = graph->adj_matrix[i];
        while (temp != NULL) {
            printf(" %d ", temp->data);
            temp = temp->next;
        }
        printf("\n");
    }
}

int main() {
    int num_vertices, src, dest;

    printf("Enter the number of vertices: ");
    scanf("%d", &num_vertices);

    Graph* graph = create_graph(num_vertices);

    printf("Enter the number of edges and their endpoints:\n");
    for (int i = 0; i < num_vertices * 2; i += 2) {
        scanf("%d%d", &src, &dest);
        add_edge(graph, src, dest);
    }

    printf("Adjacency Matrix:\n");
    print_adjacency_matrix(graph);

    free_graph(graph);

    return 0;
}

void free_graph(Graph* graph) {
    for (int i = 0; i < graph->num_vertices; i++) {
        Node* temp = graph->adj_matrix[i];
        while (temp != NULL) {
            Node* next = temp->next;
            free(temp);
            temp = next;
        }
        free(graph->adj_matrix[i]);
    }
    free(graph->adj_matrix);
    free(graph);
}