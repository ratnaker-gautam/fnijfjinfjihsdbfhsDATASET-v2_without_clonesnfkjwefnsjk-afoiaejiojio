//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Border walls
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = PATH;
            }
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

int isValidMove(int x, int y) {
    return (x >= 1 && x < HEIGHT - 1 && y >= 1 && y < WIDTH - 1 && maze[x][y] == PATH);
}

void createMaze() {
    srand(time(NULL));
    for (int i = 1; i < HEIGHT - 1; i += 2) {
        for (int j = 1; j < WIDTH - 1; j += 2) {
            maze[i][j] = WALL;

            // Choose a random direction to carve a path
            int direction = rand() % 4;
            int nx = i, ny = j;

            switch (direction) {
            case 0: // Down
                nx += 2; break;
            case 1: // Up
                nx -= 2; break;
            case 2: // Right
                ny += 2; break;
            case 3: // Left
                ny -= 2; break;
            }

            if (isValidMove(nx, ny)) {
                maze[nx][ny] = WALL;
            }
        }
    }
}

void setStartAndEnd() {
    maze[1][1] = START; // Start point
    maze[HEIGHT - 2][WIDTH - 2] = END; // End point
}

int main() {
    initializeMaze();
    createMaze();
    setStartAndEnd();
    
    printf("Generated Maze:\n");
    printMaze();

    return 0;
}