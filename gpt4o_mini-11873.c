//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

#define N 10 // Size of the maze
#define TRUE 1
#define FALSE 0

// Representing the maze as a 2D array
int maze[N][N] = {
    {1, 0, 0, 1, 1, 0, 0, 0, 1, 1},
    {1, 1, 0, 1, 1, 1, 0, 1, 0, 0},
    {0, 1, 0, 0, 0, 1, 0, 1, 1, 1},
    {1, 1, 1, 1, 0, 1, 0, 0, 0, 1},
    {0, 0, 0, 1, 1, 1, 1, 1, 0, 1},
    {1, 1, 0, 0, 0, 0, 0, 1, 1, 1},
    {0, 1, 1, 1, 1, 0, 0, 0, 0, 0},
    {1, 0, 0, 0, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 0, 0, 0, 0, 1, 0, 0},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

int visited[N][N]; // To keep track of visited cells

// Directions for moving up, right, down, left
int dRow[] = {-1, 0, 1, 0};
int dCol[] = {0, 1, 0, -1};

// Function to print the maze
void printMaze() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (visited[i][j] == TRUE)
                printf(" * "); // Visited path
            else
                printf(" %d ", maze[i][j]); // Original maze
        }
        printf("\n");
    }
}

// Depth-First Search to find the path
int findPath(int x, int y) {
    // If destination is reached
    if (x == N - 1 && y == N - 1) {
        visited[x][y] = TRUE;
        return TRUE;
    }

    // Check if the cell is valid
    if (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1 && visited[x][y] == FALSE) {
        visited[x][y] = TRUE; // Mark cell as visited

        // Explore in each direction
        for (int dir = 0; dir < 4; dir++) {
            if (findPath(x + dRow[dir], y + dCol[dir])) {
                return TRUE;
            }
        }

        // If none of the directions work out, backtrack
        visited[x][y] = FALSE;
        return FALSE;
    }

    return FALSE; // Cell is blocked or visited
}

int main() {
    // Initialize visited cells to FALSE
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            visited[i][j] = FALSE;
        }
    }

    printf("Maze:\n");
    printMaze();

    // Start recursion from the top-left corner of the maze
    if (findPath(0, 0)) {
        printf("\nA path was found:\n");
        printMaze();
    } else {
        printf("No path exists.\n");
    }

    return 0;
}