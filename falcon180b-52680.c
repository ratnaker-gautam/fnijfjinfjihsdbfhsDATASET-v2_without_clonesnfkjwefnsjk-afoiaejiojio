//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

void createMaze(char maze[ROWS][COLS]);
void printMaze(char maze[ROWS][COLS]);
int isValid(int x, int y);

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    createMaze(maze);
    printMaze(maze);
    return 0;
}

void createMaze(char maze[ROWS][COLS]) {
    int x, y;
    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            maze[x][y] = '#';
        }
    }

    int startX = rand() % ROWS;
    int startY = rand() % COLS;
    maze[startX][startY] = 'S';

    int endX = rand() % ROWS;
    int endY = rand() % COLS;
    maze[endX][endY] = 'E';

    int count = 0;
    while (count < 10) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (maze[x][y] == '#' && isValid(x, y)) {
            maze[x][y] = '.';
            count++;
        }
    }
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

int isValid(int x, int y) {
    if (x >= 0 && x < ROWS && y >= 0 && y < COLS) {
        return 1;
    }
    return 0;
}