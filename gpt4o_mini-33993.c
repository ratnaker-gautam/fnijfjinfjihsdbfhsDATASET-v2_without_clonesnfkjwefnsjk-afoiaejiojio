//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

void initializeMaze(int maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1; // Initialize all cells as walls (1)
        }
    }
}

void carvePath(int maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}}; // down, right, up, left
    int dirIndex, newX, newY, temp;

    // Randomize the directions to ensure variablity
    for (int i = 3; i > 0; i--) {
        dirIndex = rand() % (i + 1);
        temp = directions[i][0];
        directions[i][0] = directions[dirIndex][0];
        directions[dirIndex][0] = temp;

        temp = directions[i][1];
        directions[i][1] = directions[dirIndex][1];
        directions[dirIndex][1] = temp;
    }

    for (int i = 0; i < 4; i++) {
        newX = x + directions[i][0] * 2;
        newY = y + directions[i][1] * 2;

        if (newX > 0 && newX < WIDTH - 1 && newY > 0 && newY < HEIGHT - 1 && maze[newY][newX] == 1) {
            maze[newY][newX] = 0; // Clear the cell
            maze[y + directions[i][1]][x + directions[i][0]] = 0; // Clear the wall between
            carvePath(maze, newX, newY); // Recursive call
        }
    }
}

void printMaze(int maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#"); // Wall
            } else {
                printf(" "); // Path
            }
        }
        printf("\n");
    }
}

int main() {
    int maze[HEIGHT][WIDTH];
    srand(time(NULL));

    initializeMaze(maze);
    maze[1][1] = 0; // Start point
    carvePath(maze, 1, 1); // Generate the maze
    maze[HEIGHT-2][WIDTH-2] = 0; // End point

    printf("Generated Maze:\n");
    printMaze(maze);

    return 0;
}