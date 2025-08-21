//Falcon2-11B DATASET v1.0 Category: Graph representation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A node in the graph
struct Node {
    int vertex;
    int weight;
    struct Node *next;
};

// A graph is represented by an array of nodes
struct Graph {
    int numNodes;
    int numEdges;
    struct Node **adjList;
};

// Function to add an edge to the graph
void addEdge(struct Graph *graph, int from, int to, int weight) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->vertex = to;
    newNode->weight = weight;
    newNode->next = graph->adjList[from];
    graph->adjList[from] = newNode;
    graph->numEdges++;
}

// Function to find the shortest path between two nodes
void findShortestPath(struct Graph *graph, int source, int dest) {
    int visited[graph->numNodes];
    int shortestPath[graph->numNodes];
    for (int i = 0; i < graph->numNodes; i++) {
        visited[i] = false;
        shortestPath[i] = -1;
    }

    // Mark the source node as visited
    visited[source] = true;

    // Set the shortest path for the source node to itself
    shortestPath[source] = 0;

    // Recursive function to find the shortest path
    void findShortestPathRecursive(struct Graph *graph, int node, int *visited, int *shortestPath) {
        visited[node] = true;

        // If we've reached the destination node, we're done
        if (node == dest) {
            return;
        }

        // Recurse through all adjacent nodes
        for (struct Node *adjNode = graph->adjList[node]; adjNode!= NULL; adjNode = adjNode->next) {
            int nextNode = adjNode->vertex;

            // If the adjacent node hasn't been visited, recurse
            if (!visited[nextNode]) {
                findShortestPathRecursive(graph, nextNode, visited, shortestPath);
            }

            // If the adjacent node has been visited, check if the current path to it is shorter than the current shortest path
            if (shortestPath[nextNode]!= -1) {
                int currentPath = shortestPath[node] + adjNode->weight;
                if (currentPath < shortestPath[nextNode]) {
                    shortestPath[nextNode] = currentPath;
                }
            }
        }
    }

    // Call the recursive function to find the shortest path
    findShortestPathRecursive(graph, source, visited, shortestPath);

    // Print the shortest path
    printf("Shortest path from %d to %d is %d\n", source, dest, shortestPath[dest]);
}

int main() {
    struct Graph *graph = (struct Graph *)malloc(sizeof(struct Graph));
    graph->numNodes = 6;
    graph->numEdges = 5;
    graph->adjList = (struct Node **)malloc(graph->numNodes * sizeof(struct Node *));

    // Add some edges to the graph
    addEdge(graph, 0, 1, 5);
    addEdge(graph, 0, 2, 10);
    addEdge(graph, 1, 2, 8);
    addEdge(graph, 2, 3, 9);
    addEdge(graph, 3, 4, 7);
    addEdge(graph, 4, 5, 6);

    // Find the shortest path from node 0 to node 5
    findShortestPath(graph, 0, 5);

    return 0;
}