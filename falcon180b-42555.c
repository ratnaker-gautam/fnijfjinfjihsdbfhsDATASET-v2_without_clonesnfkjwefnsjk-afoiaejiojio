//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000
#define INITIAL_CAPACITY 10

// Graph representation using adjacency list
typedef struct node {
    char name[50];
    int num_edges;
    int *edges;
} Node;

// Function to initialize graph
void initGraph(Node *graph, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        graph[i].num_edges = 0;
        graph[i].edges = NULL;
    }
}

// Function to add edge to graph
void addEdge(Node *graph, int src, int dest) {
    graph[src].num_edges++;
    graph[src].edges = realloc(graph[src].edges, sizeof(int) * graph[src].num_edges);
    graph[src].edges[graph[src].num_edges - 1] = dest;
}

// Function to print graph
void printGraph(Node *graph, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        printf("%s: ", graph[i].name);
        for (int j = 0; j < graph[i].num_edges; j++) {
            printf("%d ", graph[i].edges[j]);
        }
        printf("\n");
    }
}

int main() {
    FILE *fp;
    char filename[100];

    // Prompt user for filename
    printf("Enter filename: ");
    scanf("%s", filename);

    // Open file for reading
    fp = fopen(filename, "r");

    // Check if file exists
    if (fp == NULL) {
        printf("File does not exist.\n");
        exit(1);
    }

    // Read in number of nodes and edges
    int num_nodes, num_edges;
    fscanf(fp, "%d %d", &num_nodes, &num_edges);

    // Initialize graph
    Node graph[MAX_NODES];
    initGraph(graph, num_nodes);

    // Read in edges
    char name1[50], name2[50];
    while (fscanf(fp, "%s %s", name1, name2)!= EOF) {
        int src, dest;
        for (int i = 0; i < num_nodes; i++) {
            if (strcmp(name1, graph[i].name) == 0) {
                src = i;
                break;
            }
        }
        for (int j = 0; j < num_nodes; j++) {
            if (strcmp(name2, graph[j].name) == 0) {
                dest = j;
                break;
            }
        }
        addEdge(graph, src, dest);
    }

    // Close file
    fclose(fp);

    // Print graph
    printGraph(graph, num_nodes);

    return 0;
}