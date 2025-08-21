//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 10

// Struct for a graph
typedef struct {
    int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
} Graph;

// Function to initialize the graph
void initGraph(Graph* g) {
    g->numVertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++)
        for (int j = 0; j < MAX_VERTICES; j++)
            g->adjacencyMatrix[i][j] = 0; // Boring, but necessary!
}

// Function to add vertices
void addVertex(Graph* g) {
    if (g->numVertices < MAX_VERTICES) {
        g->numVertices++;
        printf("Vertex %d added! Seems you’re making friends!\n", g->numVertices);
    } else {
        printf("Oops! No room for more friends. The party is full!\n");
    }
}

// Function to add edges
void addEdge(Graph* g, int start, int end) {
    if (start >= 0 && start < g->numVertices && end >= 0 && end < g->numVertices) {
        g->adjacencyMatrix[start][end] = 1; // This edge is strong like my coffee!
        g->adjacencyMatrix[end][start] = 1; // Add it both ways, like a good hug!
        printf("Friendship established between Vertex %d and Vertex %d!\n", start, end);
    } else {
        printf("Error! One of those vertices doesn’t exist. Maybe they ghosted you?\n");
    }
}

// Function to display the graph
void displayGraph(Graph* g) {
    printf("Graph Connections:\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("Vertex %d: ", i);
        for (int j = 0; j < g->numVertices; j++) {
            if (g->adjacencyMatrix[i][j] == 1) {
                printf(" %d ", j);
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    Graph myGraph;
    initGraph(&myGraph); // Set the stage, folks!

    // Let’s add some vertices, shall we?
    for (int i = 0; i < 5; i++) {
        addVertex(&myGraph);
    }

    // Making some friendships (edges) – nothing serious!
    addEdge(&myGraph, 0, 1);
    addEdge(&myGraph, 0, 2);
    addEdge(&myGraph, 1, 2);
    addEdge(&myGraph, 3, 4);
    addEdge(&myGraph, 1, 3); // A love triangle? Oh no!

    // Displaying the graph that has more drama than a soap opera
    displayGraph(&myGraph);

    // Check for a party at vertex 2!
    printf("Is Vertex 2 hosting a party? Let's check its friends!\n");
    for(int i = 0; i < myGraph.numVertices; i++) {
        if(myGraph.adjacencyMatrix[2][i] == 1) {
            printf("Vertex 2 knows Vertex %d. Yum, party snacks!\n", i);
        }
    }

    // A little farewell
    printf("As our graph party closes, remember: In the social network of life, every edge counts!\n");

    return 0; // The end of the show, folks!
}