//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// A graph is a data structure that consists of a finite set of vertices and a set of edges that connect these vertices.
// A graph can be represented in many ways, but one common way is to use an adjacency matrix.
// An adjacency matrix is a two-dimensional array where the value at each position represents the weight of the edge between the corresponding vertices.
// If there is no edge between two vertices, the value at the corresponding position is 0.

// In this example, we will create a graph with 5 vertices and 6 edges.
// The graph will be represented using an adjacency matrix.

// The first step is to create the adjacency matrix.
int adjacencyMatrix[5][5] = {
    {0, 1, 0, 0, 0},
    {1, 0, 1, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 1, 0, 1},
    {0, 0, 0, 1, 0}
};

// The next step is to create a function to print the adjacency matrix.
void printAdjacencyMatrix() {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", adjacencyMatrix[i][j]);
        }
        printf("\n");
    }
}

// The next step is to create a function to add an edge to the graph.
void addEdge(int source, int destination) {
    adjacencyMatrix[source][destination] = 1;
    adjacencyMatrix[destination][source] = 1;
}

// The next step is to create a function to remove an edge from the graph.
void removeEdge(int source, int destination) {
    adjacencyMatrix[source][destination] = 0;
    adjacencyMatrix[destination][source] = 0;
}

// The next step is to create a function to check if there is an edge between two vertices.
int hasEdge(int source, int destination) {
    return adjacencyMatrix[source][destination] == 1;
}

// The next step is to create a function to get the weight of an edge.
int getWeight(int source, int destination) {
    return adjacencyMatrix[source][destination];
}

// The next step is to create a function to set the weight of an edge.
void setWeight(int source, int destination, int weight) {
    adjacencyMatrix[source][destination] = weight;
}

// The next step is to create a function to get the number of vertices in the graph.
int getNumVertices() {
    return 5;
}

// The next step is to create a function to get the number of edges in the graph.
int getNumEdges() {
    int numEdges = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (adjacencyMatrix[i][j] == 1) {
                numEdges++;
            }
        }
    }
    return numEdges;
}

// The next step is to create a function to print the graph.
void printGraph() {
    printf("Adjacency Matrix:\n");
    printAdjacencyMatrix();
    printf("Number of Vertices: %d\n", getNumVertices());
    printf("Number of Edges: %d\n", getNumEdges());
}

// The next step is to create a function to test the graph.
void testGraph() {
    // Add an edge to the graph.
    addEdge(0, 1);

    // Remove an edge from the graph.
    removeEdge(0, 1);

    // Check if there is an edge between two vertices.
    int hasEdgeResult = hasEdge(0, 1);

    // Get the weight of an edge.
    int weight = getWeight(0, 1);

    // Set the weight of an edge.
    setWeight(0, 1, 2);

    // Get the number of vertices in the graph.
    int numVertices = getNumVertices();

    // Get the number of edges in the graph.
    int numEdges = getNumEdges();

    // Print the graph.
    printGraph();
}

// The main function.
int main() {
    testGraph();
    return 0;
}