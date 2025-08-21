//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: visionary
/* This is a visionary style C program to solve the Graph Coloring Problem using the backtracking algorithm. */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define MAX_COLOR 6

// Function to check if a solution is safe or not
int check_solution(int graph[V][V], int solution[V], int v, int c)
{
    // Check for the row
    for(int i = 0; i < V; i++)
    {
        if(graph[v][i] && solution[i] == c)
            return 0;
    }

    // Check for the column
    for(int i = 0; i < V; i++)
    {
        if(graph[i][v] && solution[i] == c)
            return 0;
    }

    // Check for the diagonal
    for(int i = 0; i < V; i++)
    {
        if(graph[i][v] && abs(i - v) == abs(solution[i] - c))
            return 0;
    }

    return 1;
}

// Function to backtrack and find a solution
void backtrack(int graph[V][V], int solution[V], int v, int c)
{
    // Base case
    if(v == V)
    {
        printf("Solution found!\n");
        for(int i = 0; i < V; i++)
            printf("%d ", solution[i]);
        printf("\n");
        exit(0);
    }

    // Try all possible colors
    for(int c = 1; c <= MAX_COLOR; c++)
    {
        // Check if the current color is valid
        if(check_solution(graph, solution, v, c))
        {
            solution[v] = c;
            backtrack(graph, solution, v + 1, 1);
        }
    }
}

int main()
{
    // Initialize the graph
    int graph[V][V] = {{0, 1, 1, 0, 0},
                      {1, 0, 1, 1, 0},
                      {1, 1, 0, 1, 1},
                      {0, 1, 1, 0, 1},
                      {0, 0, 1, 1, 0},
                      {1, 1, 1, 1, 1},
                      {1, 1, 1, 1, 1},
                      {1, 1, 1, 1, 1},
                      {1, 1, 1, 1, 1}};

    // Initialize the solution array
    int solution[V] = {0};

    // Seed the random number generator
    srand(time(0));

    // Call the backtrack function
    backtrack(graph, solution, 0, 1);

    return 0;
}