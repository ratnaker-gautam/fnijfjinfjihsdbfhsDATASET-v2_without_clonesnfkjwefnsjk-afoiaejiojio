//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define V 9

// Number of vertices in the graph

int graph[V][V];

// Adjacency matrix representation of the graph

// Function to add an edge to the graph

void addedge(int u, int v)

{

    graph[u][v] = 1;

    graph[v][u] = 1;

}

// Function to print the graph

void printgraph()

{

    int i, j;

    for (i = 0; i < V; i++)

    {

        for (j = 0; j < V; j++)

        {

            if (graph[i][j] == 1)

                printf(" %d ", j);

        }

        printf("\n");

    }

}

// Function to perform depth first search on the graph

void dfs(int v, int visited[V])

{

    visited[v] = 1;

    printf("%d ", v);

    int i;

    for (i = 0; i < V; i++)

    {

        if (graph[v][i] == 1 && visited[i] == 0)

        {

            dfs(i, visited);

        }

    }

}

// Main function

int main()

{

    int i, j;

    // Add edges to the graph

    addedge(0, 1);

    addedge(0, 2);

    addedge(1, 2);

    addedge(2, 0);

    addedge(2, 3);

    addedge(2, 4);

    addedge(3, 4);

    addedge(4, 3);

    addedge(4, 5);

    addedge(5, 4);

    addedge(5, 6);

    addedge(6, 5);

    addedge(6, 7);

    addedge(7, 6);

    addedge(7, 8);

    addedge(8, 7);

    // Print the graph

    printf("Adjacency matrix representation of the graph:\n");

    printgraph();

    // Perform depth first search on the graph

    int visited[V];

    for (i = 0; i < V; i++)

    {

        visited[i] = 0;

    }

    for (i = 0; i < V; i++)

    {

        if (visited[i] == 0)

        {

            printf("\nDepth first search starting from vertex %d:\n", i);

            dfs(i, visited);

            printf("\n");

        }

    }

    return 0;

}