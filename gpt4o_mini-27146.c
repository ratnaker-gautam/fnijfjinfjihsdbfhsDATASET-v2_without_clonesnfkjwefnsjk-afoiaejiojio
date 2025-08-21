//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];

// Possible directions to move: up, right, down, left
Position directions[] = {
    { -1, 0 }, // Up
    { 0, 1 },  // Right
    { 1, 0 },  // Down
    { 0, -1 }  // Left
};

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

int isValid(int x, int y) {
    return (x > 0 && x < HEIGHT - 1 && y > 0 && y < WIDTH - 1);
}

void carveMaze(int x, int y) {
    maze[x][y] = PATH;

    // Randomize directions
    for (int i = 0; i < 4; i++) {
        int randIndex = rand() % 4;
        Position temp = directions[i];
        directions[i] = directions[randIndex];
        directions[randIndex] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i].x * 2;
        int newY = y + directions[i].y * 2;

        if (isValid(newX, newY) && maze[newX][newY] == WALL) {
            // Carve a path
            maze[x + directions[i].x][y + directions[i].y] = PATH;
            carveMaze(newX, newY);
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    initializeMaze();
    carveMaze(1, 1); // Start carving from (1, 1)

    printMaze(); // Print the generated maze

    return 0;
}