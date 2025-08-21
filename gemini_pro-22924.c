//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <assert.h>

// Graph representation using adjacency list
struct Graph {
    int V; // Number of vertices
    int E; // Number of edges
    struct Edge *edges; // Pointer to array of edges
};

// Edge representation for adjacency list
struct Edge {
    int src; // Source vertex
    int dest; // Destination vertex
    int weight; // Weight of the edge
};

// Create the structure containing the graph
struct Graph *createGraph(int V, int E)
{
    struct Graph *graph = malloc(sizeof(struct Graph));
    graph->V = V;
    graph->E = E;

    // Allocate memory for the array of edges
    graph->edges = malloc(graph->E * sizeof(struct Edge));

    return graph;
}

// Add an edge to the graph
void addEdge(struct Graph *graph, int src, int dest, int weight)
{
    // Add an edge from src to dest
    graph->edges[graph->E].src = src;
    graph->edges[graph->E].dest = dest;
    graph->edges[graph->E].weight = weight;

    // Increment the number of edges
    graph->E++;
}

// Print the graph
void printGraph(struct Graph *graph)
{
    for (int i = 0; i < graph->E; i++) {
        printf("%d %d %d\n", graph->edges[i].src, graph->edges[i].dest, graph->edges[i].weight);
    }
}

// In a 2D array, represents the grid
int grid[10][10];

// Depth-first search
int DFS(int r, int c)
{
    if (r < 0 || r >= 10 || c < 0 || c >= 10) {
        return 0;
    }
    if (grid[r][c] == 1) {
        return 0;
    }
    if (grid[r][c] == 3) {
        return 1;
    }
    grid[r][c] = 2;
    if (DFS(r + 1, c) || DFS(r - 1, c) || DFS(r, c + 1) || DFS(r, c - 1)) {
        return 1;
    }
    return 0;
}

// Breadth-first search
int BFS(int r, int c)
{
    int queue[100];
    int front = 0;
    int rear = 0;
    int visited[10][10] = {0};

    queue[rear++] = r * 10 + c;
    visited[r][c] = 1;

    while (front < rear) {
        int curr = queue[front++];
        int cr = curr / 10;
        int cc = curr % 10;

        if (grid[cr][cc] == 3) {
            return 1;
        }

        if (cr + 1 < 10 && visited[cr + 1][cc] == 0 && grid[cr + 1][cc] != 1) {
            queue[rear++] = (cr + 1) * 10 + cc;
            visited[cr + 1][cc] = 1;
        }
        if (cr - 1 >= 0 && visited[cr - 1][cc] == 0 && grid[cr - 1][cc] != 1) {
            queue[rear++] = (cr - 1) * 10 + cc;
            visited[cr - 1][cc] = 1;
        }
        if (cc + 1 < 10 && visited[cr][cc + 1] == 0 && grid[cr][cc + 1] != 1) {
            queue[rear++] = cr * 10 + (cc + 1);
            visited[cr][cc + 1] = 1;
        }
        if (cc - 1 >= 0 && visited[cr][cc - 1] == 0 && grid[cr][cc - 1] != 1) {
            queue[rear++] = cr * 10 + (cc - 1);
            visited[cr][cc - 1] = 1;
        }
    }

    return 0;
}

// Main function
int main()
{
    // create grid
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            grid[i][j] = 0;
        }
    }

    // add walls
    grid[1][1] = 1;
    grid[1][2] = 1;
    grid[1][3] = 1;
    grid[3][1] = 1;
    grid[3][2] = 1;
    grid[3][3] = 1;

    // add start and end points
    grid[0][0] = 2;
    grid[9][9] = 3;

    // find path using DFS
    if (DFS(0, 0)) {
        printf("Path found using DFS!\n");
    } else {
        printf("No path found using DFS!\n");
    }

    // find path using BFS
    if (BFS(0, 0)) {
        printf("Path found using BFS!\n");
    } else {
        printf("No path found using BFS!\n");
    }

    return 0;
}