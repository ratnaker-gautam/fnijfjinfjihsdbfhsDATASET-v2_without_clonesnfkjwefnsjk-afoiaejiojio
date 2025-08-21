//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

void printMaze(char maze[10][10], int startX, int startY) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (i == startX && j == startY) {
                printf("S");
            } else if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void generateMaze(char maze[10][10], int startX, int startY) {
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int currentX = startX;
    int currentY = startY;
    int nextX, nextY;
    int count = 0;

    while (count < 10) {
        int dir = rand() % 4;
        nextX = currentX + directions[dir][0];
        nextY = currentY + directions[dir][1];

        if (nextX >= 0 && nextX < 10 && nextY >= 0 && nextY < 10 && maze[nextX][nextY] == 0) {
            maze[currentX][currentY] = 1;
            maze[nextX][nextY] = 1;
            currentX = nextX;
            currentY = nextY;
            count++;
        } else {
            currentX = startX;
            currentY = startY;
        }
    }
}

int main() {
    srand(time(NULL));

    char maze[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            maze[i][j] = 0;
        }
    }

    int startX = rand() % 10;
    int startY = rand() % 10;

    generateMaze(maze, startX, startY);

    printMaze(maze, startX, startY);

    return 0;
}