//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: complete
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

Point directions[] = {
    { 0, 2 },  // Up
    { 2, 0 },  // Right
    { 0, -2 }, // Down
    { -2, 0 }  // Left
};

char maze[HEIGHT][WIDTH];

void initMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y % 2 == 1 && x % 2 == 1) {
                maze[y][x] = PATH;
            } else {
                maze[y][x] = WALL;
            }
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

void shuffleDirections(Point* directions, int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Point temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }
}

int isInBounds(int x, int y) {
    return x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1;
}

void generateMaze(int x, int y) {
    shuffleDirections(directions, sizeof(directions) / sizeof(Point));

    for (int i = 0; i < 4; i++) {
        int dirX = directions[i].x;
        int dirY = directions[i].y;
        int newX = x + dirX;
        int newY = y + dirY;

        if (isInBounds(newX, newY) && maze[newY][newX] == WALL) {
            maze[y + dirY / 2][x + dirX / 2] = PATH; // Remove wall
            maze[newY][newX] = PATH; // Mark the path
            generateMaze(newX, newY);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initMaze();
    generateMaze(1, 1); // Start generating from (1, 1)

    printMaze();
    return 0;
}