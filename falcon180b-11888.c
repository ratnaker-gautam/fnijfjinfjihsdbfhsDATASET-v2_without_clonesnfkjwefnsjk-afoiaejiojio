//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS] = {0};
int visited[ROWS][COLS] = {0};

void generateMaze(int x, int y) {
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int choice;

    visited[x][y] = 1;

    srand(time(0));
    choice = rand() % 4;

    switch (choice) {
        case 0: // up
            if (x > 0 && visited[x - 1][y] == 0) {
                maze[x][y] |= 1;
                generateMaze(x - 1, y);
            }
            break;
        case 1: // down
            if (x < ROWS - 1 && visited[x + 1][y] == 0) {
                maze[x][y] |= 2;
                generateMaze(x + 1, y);
            }
            break;
        case 2: // left
            if (y > 0 && visited[x][y - 1] == 0) {
                maze[x][y] |= 4;
                generateMaze(x, y - 1);
            }
            break;
        case 3: // right
            if (y < COLS - 1 && visited[x][y + 1] == 0) {
                maze[x][y] |= 8;
                generateMaze(x, y + 1);
            }
            break;
    }
}

int main() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            visited[i][j] = 0;
        }
    }

    generateMaze(0, 0);

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 0) {
                maze[i][j] = -1;
            }
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }

    return 0;
}