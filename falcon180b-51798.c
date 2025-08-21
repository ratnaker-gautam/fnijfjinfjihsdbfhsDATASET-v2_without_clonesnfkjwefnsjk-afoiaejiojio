//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

enum {
    WALL = 1,
    PATH = 0
};

void generateMaze(char maze[ROWS][COLS]);
void printMaze(char maze[ROWS][COLS]);

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    generateMaze(maze);
    printMaze(maze);
    return 0;
}

void generateMaze(char maze[ROWS][COLS]) {
    int x, y;
    for (x = 0; x < COLS; x++) {
        maze[0][x] = WALL;
        maze[ROWS - 1][x] = WALL;
    }
    for (y = 0; y < ROWS; y++) {
        maze[y][0] = WALL;
        maze[y][COLS - 1] = WALL;
    }

    int count = 0;
    while (count < ROWS * COLS - 4 * ROWS - 4 * COLS) {
        int dx, dy;
        do {
            dx = rand() % ROWS;
            dy = rand() % COLS;
        } while (maze[dx][dy] == WALL);

        maze[dx][dy] = PATH;

        int k = 0;
        while (k < 4 && (dx + k < ROWS - 1 && maze[dx + k][dy] == WALL) &&
                (dy + k < COLS - 1 && maze[dx][dy + k] == WALL)) {
            maze[dx + k][dy] = PATH;
            maze[dx][dy + k] = PATH;
            k++;
        }
        count++;
    }
}

void printMaze(char maze[ROWS][COLS]) {
    int x, y;
    for (x = 0; x < COLS; x++) {
        for (y = 0; y < ROWS; y++) {
            if (maze[y][x] == WALL) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}