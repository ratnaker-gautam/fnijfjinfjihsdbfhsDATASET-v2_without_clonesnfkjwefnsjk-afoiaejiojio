//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21 // Width of the maze (should be odd)
#define HEIGHT 21 // Height of the maze (should be odd)
#define EMPTY 0
#define WALL 1

typedef struct {
    int x;
    int y;
} Position;

int maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL; // Set walls
            } else {
                maze[i][j] = EMPTY; // Set empty spaces
            }
        }
    }
}

void carvePath(int x, int y) {
    int directions[4][2] = {
        {2, 0},   // Move down
        {-2, 0},  // Move up
        {0, 2},   // Move right
        {0, -2}   // Move left
    };

    // Shuffle directions for randomization
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp[2] = {directions[i][0], directions[i][1]};
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp[0];
        directions[j][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        // Check if new position is within bounds and is a wall
        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == EMPTY) {
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = EMPTY; // Carve wall
            maze[newY][newX] = EMPTY; // Move to new position
            carvePath(newX, newY); // Recursively carve from new position
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == WALL) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(0)); // Seed for randomness
    initializeMaze();
    carvePath(1, 1); // Start carving from position (1, 1)
    
    printf("Generated Maze:\n");
    printMaze(); // Display the maze
    return 0;
}