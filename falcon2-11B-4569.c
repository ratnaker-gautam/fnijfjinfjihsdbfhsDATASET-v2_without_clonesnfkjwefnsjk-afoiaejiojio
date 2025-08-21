//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Create a 2D array to hold the maze
    int maze[100][100];
    
    // Initialize the maze with walls
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            maze[i][j] = 1;
        }
    }
    
    // Create a stack to keep track of the path
    int stack[100];
    
    // Start at the top left corner
    int x = 0;
    int y = 0;
    stack[0] = x;
    stack[1] = y;
    
    // Create a random number generator
    srand(time(NULL));
    
    // Loop until the maze is solved
    while (stack[0]!= -1) {
        // Pop the top element off the stack
        x = stack[0];
        y = stack[1];
        stack[0] = -1;
        stack[1] = -1;
        
        // Generate a random direction
        int direction = rand() % 4;
        
        // If the direction is up or down, check if there is an open path
        if (direction == 0 || direction == 1) {
            if (x > 0 && maze[x - 1][y] == 0) {
                stack[0] = x - 1;
                stack[1] = y;
                maze[x - 1][y] = 1;
            }
            if (x < 99 && maze[x + 1][y] == 0) {
                stack[0] = x + 1;
                stack[1] = y;
                maze[x + 1][y] = 1;
            }
            if (y > 0 && maze[x][y - 1] == 0) {
                stack[0] = x;
                stack[1] = y - 1;
                maze[x][y - 1] = 1;
            }
            if (y < 99 && maze[x][y + 1] == 0) {
                stack[0] = x;
                stack[1] = y + 1;
                maze[x][y + 1] = 1;
            }
        }
        
        // If the direction is left or right, check if there is an open path
        else {
            if (y > 0 && maze[x][y - 1] == 0) {
                stack[0] = x;
                stack[1] = y - 1;
                maze[x][y - 1] = 1;
            }
            if (y < 99 && maze[x][y + 1] == 0) {
                stack[0] = x;
                stack[1] = y + 1;
                maze[x][y + 1] = 1;
            }
            if (x > 0 && maze[x - 1][y] == 0) {
                stack[0] = x - 1;
                stack[1] = y;
                maze[x - 1][y] = 1;
            }
            if (x < 99 && maze[x + 1][y] == 0) {
                stack[0] = x + 1;
                stack[1] = y;
                maze[x + 1][y] = 1;
            }
        }
    }
    
    // Print the maze
    printf("Maze:\n");
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            }
            else {
                printf("#");
            }
        }
        printf("\n");
    }
    
    // Return the path
    int path[100];
    int i = 99;
    while (stack[0]!= -1) {
        path[i] = stack[0];
        i--;
        stack[0] = -1;
        stack[1] = -1;
    }
    path[i] = -1;
    
    // Print the path
    printf("Path:\n");
    for (int i = 0; i < 100; i++) {
        if (path[i]!= -1) {
            printf("(%d,%d) ", path[i], i);
        }
    }
    printf("\n");
    
    return 0;
}