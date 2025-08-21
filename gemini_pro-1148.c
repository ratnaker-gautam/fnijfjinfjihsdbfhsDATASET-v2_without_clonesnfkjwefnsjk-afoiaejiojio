//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Define the node structure
typedef struct node {
    int data;
    struct node *next;
} node;

// Define the graph structure
typedef struct graph {
    int numVertices;
    int numEdges;
    node **adjLists;
} graph;

// Create a new graph
graph *createGraph(int numVertices) {
    graph *g = (graph *)malloc(sizeof(graph));
    g->numVertices = numVertices;
    g->numEdges = 0;
    g->adjLists = (node **)malloc(numVertices * sizeof(node *));
    for (int i = 0; i < numVertices; i++) {
        g->adjLists[i] = NULL;
    }
    return g;
}

// Add an edge to the graph
void addEdge(graph *g, int src, int dest) {
    // Create a new node
    node *newNode = (node *)malloc(sizeof(node));
    newNode->data = dest;
    newNode->next = NULL;

    // Add the node to the adjacency list of the source vertex
    newNode->next = g->adjLists[src];
    g->adjLists[src] = newNode;

    // Increment the number of edges
    g->numEdges++;
}

// Print the graph
void printGraph(graph *g) {
    for (int i = 0; i < g->numVertices; i++) {
        node *temp = g->adjLists[i];
        printf("Vertex %d: ", i);
        while (temp != NULL) {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }
        printf("\n");
    }
}

// Free the graph
void freeGraph(graph *g) {
    for (int i = 0; i < g->numVertices; i++) {
        node *temp = g->adjLists[i];
        while (temp != NULL) {
            node *next = temp->next;
            free(temp);
            temp = next;
        }
    }
    free(g->adjLists);
    free(g);
}

// A utility function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// A utility function to find the minimum element in an array
int findMin(int *arr, int n) {
    int minIdx = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[minIdx]) {
            minIdx = i;
        }
    }
    return minIdx;
}

// A utility function to find the maximum element in an array
int findMax(int *arr, int n) {
    int maxIdx = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i] > arr[maxIdx]) {
            maxIdx = i;
        }
    }
    return maxIdx;
}

// A utility function to print an array
void printArray(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// A function to sort the vertices of a graph in topological order
void topologicalSort(graph *g) {
    // Create a stack to store the sorted vertices
    int *stack = (int *)malloc(g->numVertices * sizeof(int));
    int top = -1;

    // Create a visited array to keep track of visited vertices
    int *visited = (int *)calloc(g->numVertices, sizeof(int));

    // Iterate over all vertices
    for (int i = 0; i < g->numVertices; i++) {
        // If the vertex is not visited, perform DFS
        if (!visited[i]) {
            topologicalSortDFS(g, i, visited, stack, &top);
        }
    }

    // Print the sorted vertices
    while (top >= 0) {
        printf("%d ", stack[top--]);
    }

    // Free the memory
    free(stack);
    free(visited);
}

// A recursive function to perform DFS on a graph
void topologicalSortDFS(graph *g, int v, int *visited, int *stack, int *top) {
    // Mark the vertex as visited
    visited[v] = 1;

    // Iterate over all adjacent vertices
    node *temp = g->adjLists[v];
    while (temp != NULL) {
        // If the adjacent vertex is not visited, perform DFS
        if (!visited[temp->data]) {
            topologicalSortDFS(g, temp->data, visited, stack, top);
        }
        temp = temp->next;
    }

    // Push the vertex to the stack
    stack[++*top] = v;
}

// Driver code
int main() {
    // Create a graph
    graph *g = createGraph(6);

    // Add edges to the graph
    addEdge(g, 0, 1);
    addEdge(g, 0, 2);
    addEdge(g, 1, 3);
    addEdge(g, 1, 4);
    addEdge(g, 2, 4);
    addEdge(g, 3, 5);
    addEdge(g, 4, 5);

    // Print the graph
    printGraph(g);

    // Sort the vertices in topological order
    topologicalSort(g);

    // Free the graph
    freeGraph(g);

    return 0;
}