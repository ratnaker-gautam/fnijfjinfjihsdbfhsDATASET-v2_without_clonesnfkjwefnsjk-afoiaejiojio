//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A surreal representation of a graph where dreams become vertices and nightmares, edges

// Structure to represent a vertex in the dreamscape
typedef struct Vertex {
    int id;
    char *name;
} Vertex;

// Structure to represent an edge in our wonderland
typedef struct Edge {
    Vertex *source;
    Vertex *destination;
    char *description;
} Edge;

// Structure to represent the magical graph
typedef struct Graph {
    int numVertices;
    Vertex **vertices;
    int numEdges;
    Edge **edges;
} Graph;

// Create a swirling vortex of vertices
Vertex* createVertex(int id, const char *name) {
    Vertex *newVertex = (Vertex *)malloc(sizeof(Vertex));
    newVertex->id = id;
    newVertex->name = malloc(100 * sizeof(char));
    snprintf(newVertex->name, 100, "%s", name);
    return newVertex;
}

// Create a bridge of edges between two places in the mind
Edge* createEdge(Vertex *src, Vertex *dest, const char *description) {
    Edge *newEdge = (Edge *)malloc(sizeof(Edge));
    newEdge->source = src;
    newEdge->destination = dest;
    newEdge->description = malloc(100 * sizeof(char));
    snprintf(newEdge->description, 100, "%s", description);
    return newEdge;
}

// Create the dreamland graph
Graph* createGraph(int numVertices) {
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    graph->numVertices = numVertices;
    graph->vertices = (Vertex **)malloc(numVertices * sizeof(Vertex *));
    graph->numEdges = 0;
    graph->edges = NULL; // Initially no edges
    return graph;
}

// Add a vertex to our graph universe
void addVertex(Graph *graph, int id, const char *name) {
    graph->vertices[id] = createVertex(id, name);
}

// Initialize edges in the dreamscape
void addEdge(Graph *graph, Vertex *src, Vertex *dest, const char *description) {
    graph->numEdges++;
    graph->edges = realloc(graph->edges, graph->numEdges * sizeof(Edge *));
    graph->edges[graph->numEdges - 1] = createEdge(src, dest, description);
}

// Display the whimsical graph
void displayGraph(Graph *graph) {
    printf("Dreamscape consists of:\n");
    for (int i = 0; i < graph->numVertices; i++) {
        printf("Vertex %d: %s\n", graph->vertices[i]->id, graph->vertices[i]->name);
    }
    printf("\nConnections bewildered:\n");
    for (int i = 0; i < graph->numEdges; i++) {
        printf("%s connects [%s] to [%s]\n", 
            graph->edges[i]->description, 
            graph->edges[i]->source->name, 
            graph->edges[i]->destination->name);
    }
}

// Release the dreams and unshackle the memories
void freeGraph(Graph *graph) {
    for (int i = 0; i < graph->numVertices; i++) {
        free(graph->vertices[i]->name);
        free(graph->vertices[i]);
    }
    for (int i = 0; i < graph->numEdges; i++) {
        free(graph->edges[i]->description);
        free(graph->edges[i]);
    }
    free(graph->vertices);
    free(graph->edges);
    free(graph);
}

// In a realm of endless twilight: let us conjure a graph
int main() {
    Graph *dreamGraph = createGraph(5);

    addVertex(dreamGraph, 0, "Cloud of Whispers");
    addVertex(dreamGraph, 1, "Eternal Echo");
    addVertex(dreamGraph, 2, "Shattered Mirror");
    addVertex(dreamGraph, 3, "Labyrinth of Time");
    addVertex(dreamGraph, 4, "Whimsical Wisp");

    addEdge(dreamGraph, dreamGraph->vertices[0], dreamGraph->vertices[1], "carries whispers of forgotten tales");
    addEdge(dreamGraph, dreamGraph->vertices[1], dreamGraph->vertices[2], "reflects fragmented truths");
    addEdge(dreamGraph, dreamGraph->vertices[2], dreamGraph->vertices[3], "wanders through the corridors of yesterday");
    addEdge(dreamGraph, dreamGraph->vertices[3], dreamGraph->vertices[4], "sparkles with chaotic joy");
    addEdge(dreamGraph, dreamGraph->vertices[4], dreamGraph->vertices[0], "encircles the essence once more");
    
    displayGraph(dreamGraph);

    freeGraph(dreamGraph);
    return 0;
}