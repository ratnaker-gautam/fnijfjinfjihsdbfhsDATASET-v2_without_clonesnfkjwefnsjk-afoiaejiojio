//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: calm
#include <stdio.h>
#include <stdbool.h>

#define ROW 5
#define COL 5

// Function to print the maze
void printMaze(int maze[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (maze[i][j] == 1) 
                printf("# ");
            else 
                printf("  ");
        }
        printf("\n");
    }
}

// Function to check if the current position is valid
bool isValidMove(int maze[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && maze[x][y] == 0);
}

// Function to find the path in the maze
bool findPath(int maze[ROW][COL], int x, int y, int path[ROW][COL]) {
    // Base case: if we reach the destination
    if (x == ROW - 1 && y == COL - 1) {
        path[x][y] = 1; 
        return true;
    }

    // Check if the current position is valid
    if (isValidMove(maze, x, y)) {
        path[x][y] = 1; // Mark the cell in the path
        
        // Move down
        if (findPath(maze, x + 1, y, path)) 
            return true;
        
        // Move right
        if (findPath(maze, x, y + 1, path)) 
            return true;
         
        // Move up
        if (findPath(maze, x - 1, y, path)) 
            return true;
        
        // Move left
        if (findPath(maze, x, y - 1, path)) 
            return true;

        // Backtrack: unmark the path if no move is possible
        path[x][y] = 0;
        return false;
    }
    return false;
}

int main() {
    int maze[ROW][COL] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0}
    };

    int path[ROW][COL] = {0}; // Path initialized to 0

    printf("Maze Representation (0 = Path, 1 = Wall):\n");
    printMaze(maze);

    if (findPath(maze, 0, 0, path)) {
        printf("\nPath found:\n");
        for (int i = 0; i < ROW; i++) {
            for (int j = 0; j < COL; j++) {
                if (path[i][j] == 1) 
                    printf("* ");
                else 
                    printf("  ");
            }
            printf("\n");
        }
    } else {
        printf("\nNo path found!\n");
    }

    return 0;
}