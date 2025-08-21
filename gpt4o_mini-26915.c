//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL; // Create walls
            } else {
                maze[i][j] = PATH; // Create paths
            }
        }
    }
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    int dx[] = { 2, -2, 0, 0 }; // Directions to move
    int dy[] = { 0, 0, 2, -2 };
    int order[4] = { 0, 1, 2, 3 }; // Directions will be shuffled

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + dx[order[i]];
        int newY = y + dy[order[i]];

        // Check if the new position is within bounds and is a wall
        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == PATH) {
            maze[newY][newX] = PATH; // Create a path
            maze[y + (newY-y)/2][x + (newX-x)/2] = PATH; // Remove wall between
            carvePath(maze, newX, newY); // Recur
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    char maze[HEIGHT][WIDTH];

    srand(time(NULL)); // Seed for random number generation

    initializeMaze(maze);
    carvePath(maze, 1, 1); // Start carving paths from the top-left corner

    printMaze(maze); // Display the maze
    
    return 0;
}