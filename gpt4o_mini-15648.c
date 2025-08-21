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
} Position;

void initializeMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH], Position start);
void displayMaze(char maze[HEIGHT][WIDTH]);
int isValidPosition(char maze[HEIGHT][WIDTH], int x, int y);
void carvePath(char maze[HEIGHT][WIDTH], Position current, Position next);

int main() {
    srand(time(NULL)); // Seed random number generator

    char maze[HEIGHT][WIDTH];
    initializeMaze(maze);

    Position start = {1, 1}; // Start position
    generateMaze(maze, start);

    displayMaze(maze);

    return 0;
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL; // Create walls
            } else {
                maze[y][x] = PATH; // Create paths
            }
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH], Position start) {
    int direction[4] = {0, 1, 2, 3}; // Directions: 0=N, 1=E, 2=S, 3=W
    int temp, idx;

    // Shuffle directions for randomness
    for (int i = 0; i < 4; i++) {
        idx = rand() % 4;
        temp = direction[i];
        direction[i] = direction[idx];
        direction[idx] = temp;
    }

    maze[start.y][start.x] = PATH;

    for (int i = 0; i < 4; i++) {
        int d = direction[i];
        Position next = {start.x, start.y};

        switch (d) {
            case 0: next.y -= 2; break; // North
            case 1: next.x += 2; break; // East
            case 2: next.y += 2; break; // South
            case 3: next.x -= 2; break; // West
        }

        if (isValidPosition(maze, next.x, next.y)) {
            carvePath(maze, start, next);
            generateMaze(maze, next);
        }
    }
}

int isValidPosition(char maze[HEIGHT][WIDTH], int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT && maze[y][x] == PATH);
}

void carvePath(char maze[HEIGHT][WIDTH], Position current, Position next) {
    maze[next.y][next.x] = PATH; // Mark the new position as a path
    // Carve through the wall
    maze[(current.y + next.y) / 2][(current.x + next.x) / 2] = PATH;
}

void displayMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}