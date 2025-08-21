//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

void initializeMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y);
void printMaze(char maze[HEIGHT][WIDTH]);

int main() {
    char maze[HEIGHT][WIDTH];
    srand(time(NULL)); // Seed the random number generator

    initializeMaze(maze);
    generateMaze(maze, 1, 1); // Start generating the maze from (1, 1)

    printMaze(maze);
    return 0;
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // Walls
            } else {
                maze[y][x] = ' '; // Path
            }
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4][2] = {
        {0, -2}, // Up
        {2, 0},  // Right
        {0, 2},  // Down
        {-2, 0}  // Left
    };

    // Shuffle directions to create a random maze
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp_x = directions[i][0], temp_y = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp_x;
        directions[j][1] = temp_y;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        // Check if new position is within bounds and not yet visited
        if (newX > 0 && newX < WIDTH - 1 && newY > 0 && newY < HEIGHT - 1 &&
            maze[newY][newX] == ' ') {
            maze[y + (newY - y) / 2][x + (newX - x) / 2] = ' '; // Remove wall
            generateMaze(maze, newX, newY); // Recur
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}