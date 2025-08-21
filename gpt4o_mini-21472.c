//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

char maze[HEIGHT][WIDTH];

// Functions to manage the maze
void initializeMaze() {
    // Fill the maze with walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = PATH;
            }
        }
    }
}

// Function to print the maze
void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to add walls to the maze using Prim's Algorithm
void generateMaze() {
    srand(time(NULL)); // Seed the random number generator

    // Start from an initial point (1, 1)
    maze[1][1] = PATH;

    Point walls[WIDTH * HEIGHT];
    int wallCount = 0;

    // Add the surrounding walls of the initial path
    for (int i = 0; i < 4; i++) {
        int x = 1 + (i % 2) * 2;
        int y = 1 + (i / 2) * 2;

        if (x < WIDTH && y < HEIGHT) {
            walls[wallCount++] = (Point){x, y};
        }
    }

    // Main loop of Prim's Algorithm
    while (wallCount > 0) {
        int wallIndex = rand() % wallCount;
        Point wall = walls[wallIndex];
        wallCount--;

        // Check if it's a vertical or horizontal wall
        if (wall.x % 2 == 0) { // Vertical
            if (wall.x > 1 && wall.x < WIDTH - 1 && maze[wall.y][wall.x - 1] == PATH && maze[wall.y][wall.x + 1] == PATH) {
                maze[wall.y][wall.x] = PATH;

                // Add surrounding walls to the list
                if (wall.x + 2 < WIDTH) walls[wallCount++] = (Point) {wall.x + 2, wall.y};
                if (wall.x - 2 > 0) walls[wallCount++] = (Point) {wall.x - 2, wall.y};
                if (wall.y + 1 < HEIGHT) walls[wallCount++] = (Point) {wall.x, wall.y + 1};
                if (wall.y - 1 > 0) walls[wallCount++] = (Point) {wall.x, wall.y - 1};
            }
        } else { // Horizontal
            if (wall.y > 1 && wall.y < HEIGHT - 1 && maze[wall.y - 1][wall.x] == PATH && maze[wall.y + 1][wall.x] == PATH) {
                maze[wall.y][wall.x] = PATH;

                // Add surrounding walls to the list
                if (wall.y + 2 < HEIGHT) walls[wallCount++] = (Point) {wall.x, wall.y + 2};
                if (wall.y - 2 > 0) walls[wallCount++] = (Point) {wall.x, wall.y - 2};
                if (wall.x + 1 < WIDTH) walls[wallCount++] = (Point) {wall.x + 1, wall.y};
                if (wall.x - 1 > 0) walls[wallCount++] = (Point) {wall.x - 1, wall.y};
            }
        }

        // Move the wall to the end of the array or shift walls down
        if (wallIndex < wallCount) {
            walls[wallIndex] = walls[wallCount];
        }
    }
}

int main() {
    initializeMaze();
    generateMaze();
    printMaze();

    return 0;
}