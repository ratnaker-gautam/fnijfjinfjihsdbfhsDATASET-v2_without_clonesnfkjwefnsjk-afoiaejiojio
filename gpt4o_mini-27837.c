//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '

typedef struct {
    int x;
    int y;
} Point;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;  // Walls on even indices
            } else {
                maze[i][j] = PATH;  // Paths on odd indices
            }
        }
    }
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4][2] = {
        {2, 0},   // Down
        {-2, 0},  // Up
        {0, 2},   // Right
        {0, -2}   // Left
    };

    for (int i = 0; i < 4; i++) {
        int j = rand() % 4; // Randomly select an unvisited direction
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (newX > 0 && newX < HEIGHT && newY > 0 && newY < WIDTH && maze[newX][newY] == PATH) {
            maze[x + (directions[i][0] / 2)][y + (directions[i][1] / 2)] = PATH; // Just remove the wall
            carvePath(maze, newX, newY);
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

int findStartPosition(char maze[HEIGHT][WIDTH]) {
    int startX = 1;
    int startY = 1;
    return (startX << 16) | startY;
}

void addExit(char maze[HEIGHT][WIDTH]) {
    maze[HEIGHT - 2][WIDTH - 1] = 'E';  // Exit point
}

int main() {
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);
    carvePath(maze, 1, 1);

    addExit(maze);

    int startPos = findStartPosition(maze);
    int startX = (startPos >> 16) & 0xFFFF;
    int startY = startPos & 0xFFFF;

    printf("Generated Maze:\n");
    printMaze(maze);

    printf("\nMaze Start Position: (%d, %d)\n", startX, startY);
    printf("An exit is located at the bottom right corner!\n");

    return 0;
}