//GPT-4o-mini DATASET v1.0 Category: Graph Coloring Problem ; Style: funny
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_GUESTS 10 // Maximum number of quirky guests at the party
#define MAX_COLORS 4  // Different colors for our wacky guests

// Function declarations
void printSolution(int color[]);
bool isSafe(int v, int graph[MAX_GUESTS][MAX_GUESTS], int color[], int c);
bool graphColoringUtil(int graph[MAX_GUESTS][MAX_GUESTS], int m, int color[], int v);
bool graphColoring(int graph[MAX_GUESTS][MAX_GUESTS], int m);

int main() {
    printf("Welcome to the Quirky Guest Graph Party!\n");
    printf("Let's see how we can arrange our guests without a colorful conflict!\n");

    // A party with certain guests and their friendships
    int graph[MAX_GUESTS][MAX_GUESTS] = {
        {0, 1, 1, 0, 0},
        {1, 0, 0, 1, 1},
        {1, 0, 0, 1, 0},
        {0, 1, 1, 0, 1},
        {0, 1, 0, 1, 0},
    }; // Imagine each '1' shows a friendship, a potential seating mess!

    int m = 3; // Colors available, because who needs more than three colors to draw chaos?
    
    // Check if coloring is possible
    if (graphColoring(graph, m))
        printf("Success! The guests are seated splendidly without any color clashes!\n");
    else
        printf("Alas! Too much drama! Can't seat these guests without a colorful brawl!\n");

    return 0;
}

// Function to print the solution
void printSolution(int color[]) {
    printf("Guests' Color Assignments:\n");
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (color[i] != 0) {
            printf("Guest %d: Color %d\n", i + 1, color[i]);
        }
    }
}

// Check if the current color assignment is safe for guest v
bool isSafe(int v, int graph[MAX_GUESTS][MAX_GUESTS], int color[], int c) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (graph[v][i] == 1 && color[i] == c) {
            printf("Oh no! Guest %d and Guest %d can't share Color %d. Unfortunate!\n", v + 1, i + 1, c);
            return false;
        }
    }
    return true;
}

// Util function to solve the coloring problem recursively
bool graphColoringUtil(int graph[MAX_GUESTS][MAX_GUESTS], int m, int color[], int v) {
    if (v == MAX_GUESTS) {
        printf("All guests are happy!\n");
        printSolution(color);
        return true;
    }

    for (int c = 1; c <= m; c++) {
        if (isSafe(v, graph, color, c)) {
            color[v] = c;

            if (graphColoringUtil(graph, m, color, v + 1))
                return true;

            color[v] = 0; // Reset color if it didn't lead to a solution
            printf("Guest %d didn't like Color %d, trying another color...\n", v + 1, c);
        }
    }

    return false; // Could not find a solution
}

// Main function to check if coloring is possible
bool graphColoring(int graph[MAX_GUESTS][MAX_GUESTS], int m) {
    int color[MAX_GUESTS] = {0}; // No colors assigned to start with

    if (!graphColoringUtil(graph, m, color, 0)) {
        printf("Looks like all our crazy ideas have failed!\n");
        return false;
    }

    return true; // If we managed to color the graph
}