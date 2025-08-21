//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ROWS 50
#define COLS 50
#define MAX_STEPS 100

char maze[ROWS][COLS];
bool visited[ROWS][COLS];

void generateMaze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void printMaze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int getStepCount(int x, int y) {
    int count = 0;
    while (x >= 0 && y >= 0 && x < ROWS && y < COLS && maze[x][y] == '.') {
        count++;
        x--;
        y--;
    }
    return count;
}

void printSolution(int x, int y) {
    if (x >= 0 && y >= 0 && x < ROWS && y < COLS && maze[x][y] == '.') {
        printf(" ");
    } else {
        printf("#");
    }
}

void solveMaze() {
    int startX = rand() % ROWS;
    int startY = rand() % COLS;
    int endX = rand() % ROWS;
    int endY = rand() % COLS;

    int steps = 0;
    while (steps < MAX_STEPS) {
        int x = startX;
        int y = startY;
        while (x >= 0 && y >= 0 && x < ROWS && y < COLS && maze[x][y] == '.') {
            int dx = rand() % 2 - 1;
            int dy = rand() % 2 - 1;
            if (dx == 0 && dy == 0) {
                continue;
            }
            x += dx;
            y += dy;
        }
        if (x == endX && y == endY) {
            printf("Solution found in %d steps:\n", steps);
            printMaze();
            printSolution(startX, startY);
            printSolution(endX, endY);
            exit(0);
        }
        steps++;
    }
    printf("No solution found.\n");
}

int main() {
    srand(time(NULL));
    generateMaze();
    printMaze();
    solveMaze();
    return 0;
}