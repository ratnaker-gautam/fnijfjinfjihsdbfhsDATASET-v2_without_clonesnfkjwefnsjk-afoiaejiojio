//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX 10
#define TRUE 1
#define FALSE 0

int maze[MAX][MAX] = {
    {0, 1, 0, 0, 0, 0, 1, 1, 1, 0},
    {0, 1, 0, 1, 1, 0, 1, 0, 0, 0},
    {0, 0, 0, 1, 0, 0, 0, 1, 1, 0},
    {0, 1, 1, 1, 0, 1, 1, 1, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 1, 0, 1},
    {1, 1, 1, 1, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 1, 1, 1, 1, 0},
    {0, 1, 0, 1, 0, 1, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 1, 1, 1, 1, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

int visited[MAX][MAX] = {0};

// Directions for moving in the maze (right, down, left, up)
int dirX[] = {0, 1, 0, -1};
int dirY[] = {1, 0, -1, 0};

void printMaze(int maze[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            if (visited[i][j] == 1) 
                printf(" * ");  // Path taken
            else if (maze[i][j] == 1) 
                printf(" # ");  // Wall
            else 
                printf("   ");  // Free path
        }
        printf("\n");
    }
}

int isSafe(int x, int y) {
    return (x >= 0 && x < MAX && y >= 0 && y < MAX && maze[x][y] == 0 && visited[x][y] == 0);
}

int findPath(int x, int y) {
    if (x == MAX - 1 && y == MAX - 1) {
        visited[x][y] = 1;  // Mark the end point as part of the path
        return TRUE;  // Reached destination
    }

    if (isSafe(x, y)) {
        visited[x][y] = 1;  // Mark current cell as visited

        // Explore all possible directions
        for (int i = 0; i < 4; i++) {
            if (findPath(x + dirX[i], y + dirY[i])) {
                return TRUE;  // If path is found
            }
        }

        // Backtrack if no path is found
        visited[x][y] = 0;  
        return FALSE;
    }
    
    return FALSE;  // Cell is not safe
}

int main() {
    printf("Initial Maze:\n");
    printMaze(maze);

    if (findPath(0, 0)) {
        printf("\nPath found:\n");
        printMaze(maze);
    } else {
        printf("No path exists from start to end!\n");
    }

    return 0;
}