//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VERTICES 10
#define MAX_EDGES 20
#define MAX_NAME_LENGTH 20

typedef struct Vertex {
    char name[MAX_NAME_LENGTH];
    struct Vertex *next;
} Vertex;

typedef struct Edge {
    Vertex *from;
    Vertex *to;
    int weight;
} Edge;

typedef struct Graph {
    Vertex *vertices[MAX_VERTICES];
    Edge *edges[MAX_EDGES];
    int vertexCount;
    int edgeCount;
} Graph;

// Create a surrealistic name generator
void generateName(char *name) {
    const char *adjectives[] = {"silent", "fractured", "whispering", "endless", "anxious", "colorless"};
    const char *nouns[] = {"cloud", "mirror", "shadow", "dream", "wave", "thought"};
    
    // Seed the random number generator with the current time
    srand(time(0));
    
    sprintf(name, "%s %s", adjectives[rand() % 6], nouns[rand() % 6]);
}

// Create and return a new vertex
Vertex* createVertex() {
    Vertex *vertex = (Vertex *)malloc(sizeof(Vertex));
    generateName(vertex->name);
    vertex->next = NULL;
    return vertex;
}

// Create and return a new edge
Edge* createEdge(Vertex *from, Vertex *to, int weight) {
    Edge *edge = (Edge *)malloc(sizeof(Edge));
    edge->from = from;
    edge->to = to;
    edge->weight = weight;
    return edge;
}

// Initialize the graph
Graph* createGraph() {
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    graph->vertexCount = 0;
    graph->edgeCount = 0;
    return graph;
}

// Add vertex to the graph
void addVertex(Graph *graph) {
    if (graph->vertexCount < MAX_VERTICES) {
        graph->vertices[graph->vertexCount++] = createVertex();
    } else {
        printf("The sky is full, no space for more dreams.\n");
    }
}

// Add edge to the graph
void addEdge(Graph *graph, int fromIndex, int toIndex, int weight) {
    if (graph->edgeCount < MAX_EDGES && fromIndex < graph->vertexCount && toIndex < graph->vertexCount) {
        graph->edges[graph->edgeCount++] = createEdge(graph->vertices[fromIndex], graph->vertices[toIndex], weight);
    } else {
        printf("The branches intertwine, and no edges can be forged.\n");
    }
}

// Print the graph in a surrealistic manner
void printGraph(Graph *graph) {
    printf("In the garden of vertices, they whisper:\n");
    for (int i = 0; i < graph->vertexCount; i++) {
        printf("\tVertex [%d]: %s\n", i, graph->vertices[i]->name);
    }
    printf("\nThe edges tie them with threads of time:\n");
    for (int i = 0; i < graph->edgeCount; i++) {
        printf("\tEdge [%d]: %s -> %s (Weight: %d)\n", i,
               graph->edges[i]->from->name,
               graph->edges[i]->to->name,
               graph->edges[i]->weight);
    }
}

// Clean up the allocated memory
void destroyGraph(Graph *graph) {
    for (int i = 0; i < graph->vertexCount; i++) {
        free(graph->vertices[i]);
    }
    for (int i = 0; i < graph->edgeCount; i++) {
        free(graph->edges[i]);
    }
    free(graph);
}

int main() {
    Graph *myGraph = createGraph();

    // Create some surreal vertices
    addVertex(myGraph);
    addVertex(myGraph);
    addVertex(myGraph);
    addVertex(myGraph);

    // Create surreal edges with weights birthed from emotion
    addEdge(myGraph, 0, 1, rand() % 10 + 1);
    addEdge(myGraph, 1, 2, rand() % 10 + 1);
    addEdge(myGraph, 2, 3, rand() % 10 + 1);
    addEdge(myGraph, 3, 0, rand() % 10 + 1);

    // Print the surreal graph
    printGraph(myGraph);

    // Release the dream into eternity
    destroyGraph(myGraph);
    
    return 0;
}