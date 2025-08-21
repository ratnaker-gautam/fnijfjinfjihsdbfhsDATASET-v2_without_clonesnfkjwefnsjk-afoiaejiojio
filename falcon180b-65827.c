//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void createMaze(char maze[ROWS][COLS]);
void printMaze(char maze[ROWS][COLS]);
int checkExit(int x, int y);

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    createMaze(maze);

    printf("Maze generated:\n");
    printMaze(maze);

    return 0;
}

void createMaze(char maze[ROWS][COLS]) {
    int x, y;
    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            maze[x][y] = rand() % 2? '.' : '#';
        }
    }

    // Set start and exit points
    maze[0][0] = '.';
    maze[ROWS - 1][COLS - 1] = 'E';
}

void printMaze(char maze[ROWS][COLS]) {
    int x, y;
    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            printf("%c", maze[x][y]);
        }
        printf("\n");
    }
}

int checkExit(int x, int y) {
    if (x == COLS - 1 && y == ROWS - 1) {
        return 1;
    }
    return 0;
}