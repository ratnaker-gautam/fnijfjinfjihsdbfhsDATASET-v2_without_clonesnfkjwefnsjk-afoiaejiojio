//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Function to create a maze
void createMaze(int rows, int cols) {
    // Initialize the grid with walls
    int grid[rows][cols];
    for(int i=0; i<rows; i++) {
        for(int j=0; j<cols; j++) {
            grid[i][j] = 1;
        }
    }
    
    // Start at top left corner
    int x = 0;
    int y = 0;
    
    // Recursive function to solve the maze
    int solveMaze(int x, int y, int rows, int cols) {
        // Check if at end of maze
        if(x == rows-1 && y == cols-1) {
            return 0;
        }
        
        // Check if valid move
        if(x < rows-1 && grid[x+1][y] == 0) {
            grid[x+1][y] = 1;
            x++;
        } else if(y < cols-1 && grid[x][y+1] == 0) {
            grid[x][y+1] = 1;
            y++;
        } else {
            return 1; // If no valid move, return 1
        }
        
        // Recursively call solveMaze function
        int result = solveMaze(x, y, rows, cols);
        
        // Backtrack by undoing the last move
        if(result == 1) {
            grid[x][y] = 0;
            x--;
            y--;
        }
        
        return result;
    }
    
    // Call solveMaze function to find shortest path
    int shortestPath = solveMaze(x, y, rows, cols);
    
    // Print the maze
    for(int i=0; i<rows; i++) {
        for(int j=0; j<cols; j++) {
            if(grid[i][j] == 1) {
                printf("1");
            } else {
                printf("0");
            }
        }
        printf("\n");
    }
}

int main() {
    // Set the size of the maze
    int rows = 10;
    int cols = 10;
    
    // Call createMaze function to generate the maze
    createMaze(rows, cols);
    
    return 0;
}