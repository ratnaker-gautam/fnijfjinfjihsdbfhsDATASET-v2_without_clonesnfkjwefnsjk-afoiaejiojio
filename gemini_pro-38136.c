//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Number of vertices in the graph
#define V 4 

// A utility function to check if the current color assignment
// is safe for vertex v
bool isSafe(int v, int color[], int graph[V][V], int c) 
{ 
    for (int i = 0; i < V; i++) 
        if (graph[v][i] && c == color[i]) 
            return false; 
    return true; 
} 

// A recursive utility function to solve graph coloring 
// problem
bool graphColoringUtil(int color[], int graph[V][V], int m, 
                       int v) 
{ 
    // If current index exceeds vertex count
    if (v == V) 
        return true; 
  
    // Try all colors
    for (int c = 1; c <= m; c++) 
    { 
        // Check if assignment of color c to v is safe
        if (isSafe(v, color, graph, c)) 
        { 
            color[v] = c; 
  
            // Recur for the next vertex
            if (graphColoringUtil(color, graph, m, v+1)) 
                return true; 
  
            // If assigning color c doesn't lead to a solution,
            // then remove it
            color[v] = 0; 
        } 
    } 
  
    // If no color can be assigned to this vertex, then
    // no solution exists
    return false; 
} 

// The main function that solves the graph coloring problem
bool graphColoring(int graph[V][V], int m) 
{ 
    // Initialize all color values as 0. This initialization
    // is needed correct functioning of isSafe()
    int color[V]; 
    for (int i = 0; i < V; i++) 
        color[i] = 0; 
  
    // Call the recursive function to color the graph using m
    // colors
    if (graphColoringUtil(color, graph, m, 0)) 
    { 
        // Print the solution
        printf("Solution exists:"
               " Following are the assigned colors \n"); 
        for (int i = 0; i < V; i++) 
            printf(" %d ", color[i]); 
        printf("\n"); 
        return true; 
    } 
  
    printf("Solution does not exist"); 
    return false; 
} 

// Driver code
int main() 
{ 
    /* Create following graph and test whether it is 3 colorable
      (3)---(2) 
       |   / \ 
       |  /   \ 
       | /     \ 
    (0)-------(1)  */
    int graph[V][V] = {{0, 1, 1, 1}, 
        {1, 0, 1, 0}, 
        {1, 1, 0, 1}, 
        {1, 0, 1, 0}}; 
    int m = 3; // Number of different colors 
  
    graphColoring(graph, m); 
    return 0; 
}