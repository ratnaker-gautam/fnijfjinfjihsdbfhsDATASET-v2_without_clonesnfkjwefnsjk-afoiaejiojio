//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL_CHAR '#'
#define PATH_CHAR ' '

typedef struct {
    int x, y;
} Position;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL_CHAR; // Create wall
            } else {
                maze[i][j] = PATH_CHAR; // Create path
            }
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

void carvePath(char maze[HEIGHT][WIDTH], Position pos) {
    int directions[4][2] = {
        {-2, 0}, // Up
        {2, 0},  // Down
        {0, -2}, // Left
        {0, 2}   // Right
    };

    // Shuffle directions to create random paths
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp_x = directions[i][0];
        int temp_y = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp_x;
        directions[j][1] = temp_y;
    }

    for (int i = 0; i < 4; i++) {
        int newX = pos.x + directions[i][0];
        int newY = pos.y + directions[i][1];

        if (newX > 0 && newX < HEIGHT && newY > 0 && newY < WIDTH && maze[newX][newY] == PATH_CHAR) {
            maze[pos.x + directions[i][0] / 2][pos.y + directions[i][1] / 2] = PATH_CHAR; // Carve path
            maze[newX][newY] = PATH_CHAR; // Move into the next cell
            carvePath(maze, (Position){newX, newY}); // Recur
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    char maze[HEIGHT][WIDTH];

    initializeMaze(maze);

    // Starting point for carving
    Position start = {1, 1};
    carvePath(maze, start);

    // Set entrance and exit
    maze[1][0] = PATH_CHAR; // Entrance
    maze[HEIGHT - 2][WIDTH - 1] = PATH_CHAR; // Exit

    printMaze(maze); // Print the generated maze

    return 0;
}