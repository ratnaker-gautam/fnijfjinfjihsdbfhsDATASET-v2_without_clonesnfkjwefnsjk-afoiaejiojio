//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the graph structure
typedef struct node {
    int color;
    int vertex;
    struct node *next;
} GraphNode;

// Define the graph structure
typedef struct graph {
    int numVertices;
    int numEdges;
    GraphNode *vertices;
} Graph;

// Define the function to initialize the graph
void initializeGraph(Graph *graph) {
    graph->numVertices = 0;
    graph->numEdges = 0;
    graph->vertices = NULL;
}

// Define the function to add a vertex to the graph
void addVertex(Graph *graph, int vertex) {
    if (graph->numVertices == 0) {
        graph->numVertices = 1;
        graph->vertices = malloc(sizeof(GraphNode));
        graph->vertices->color = 1;
        graph->vertices->vertex = vertex;
        graph->vertices->next = NULL;
    } else if (graph->numVertices == graph->numEdges) {
        GraphNode *newNode = malloc(sizeof(GraphNode));
        newNode->color = graph->vertices->color + 1;
        newNode->vertex = vertex;
        newNode->next = NULL;
        graph->vertices->next = newNode;
        graph->numVertices++;
    } else {
        GraphNode *newNode = malloc(sizeof(GraphNode));
        newNode->color = graph->vertices->color + 1;
        newNode->vertex = vertex;
        newNode->next = NULL;
        graph->vertices = graph->vertices->next;
        graph->vertices->next = newNode;
        graph->numVertices++;
    }
}

// Define the function to add an edge to the graph
void addEdge(Graph *graph, int vertex1, int vertex2) {
    if (vertex1 == vertex2) {
        return;
    } else {
        GraphNode *node1 = graph->vertices;
        GraphNode *node2 = graph->vertices->next;
        while (node1!= NULL) {
            if (node1->vertex == vertex1 && node2->vertex == vertex2) {
                node1->next->color = node1->color + 1;
                node1->color = node2->color + 1;
                node1->next->next->color = node1->color + 1;
                node1->color = node2->color + 1;
                return;
            }
            node1 = node1->next;
            node2 = node2->next;
        }
    }
}

// Define the function to print the graph
void printGraph(Graph *graph) {
    GraphNode *node = graph->vertices;
    while (node!= NULL) {
        printf("Vertex %d is %d\n", node->vertex, node->color);
        node = node->next;
    }
}

int main() {
    Graph graph;
    initializeGraph(&graph);

    addVertex(&graph, 1);
    addVertex(&graph, 2);
    addVertex(&graph, 3);
    addEdge(&graph, 1, 2);
    addEdge(&graph, 2, 3);
    addEdge(&graph, 1, 3);

    printGraph(&graph);

    return 0;
}