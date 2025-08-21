//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH  21 // Must be an odd number
#define MAZE_HEIGHT 21 // Must be an odd number

char maze[MAZE_HEIGHT][MAZE_WIDTH];
int dx[4] = {0, 1, 0, -1};  // Directions for X (right, down, left, up)
int dy[4] = {1, 0, -1, 0};  // Directions for Y

void initializeMaze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (i % 2 == 1 && j % 2 == 1) {
                maze[i][j] = ' '; // Empty space
            } else {
                maze[i][j] = '#'; // Wall
            }
        }
    }
}

void shuffleDirections(int *order) {
    for (int i = 0; i < 4; i++) {
        order[i] = i;
    }
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }
}

void generateMaze(int x, int y) {
    int order[4];
    shuffleDirections(order);

    for (int i = 0; i < 4; i++) {
        int dir = order[i];
        int nx = x + 2 * dx[dir];
        int ny = y + 2 * dy[dir];

        if (nx > 0 && ny > 0 && nx < MAZE_WIDTH && ny < MAZE_HEIGHT && maze[ny][nx] == ' ') {
            maze[y + dy[dir]][x + dx[dir]] = ' '; // Remove wall
            maze[ny][nx] = ' '; // Mark new cell as part of the maze
            generateMaze(nx, ny);
        }
    }
}

void printMaze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initializeMaze(); // Initialize the maze structure
    generateMaze(1, 1); // Start maze generation from (1, 1)
    printMaze(); // Print the generated maze
    return 0;
}