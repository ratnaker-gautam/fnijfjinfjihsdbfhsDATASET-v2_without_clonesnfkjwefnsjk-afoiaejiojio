//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int maze[20][20];

//Initialize maze with walls
void initMaze() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            maze[i][j] = 1;
        }
    }
}

//Generate random maze
void generateMaze() {
    int startX = rand() % 20;
    int startY = rand() % 20;
    maze[startX][startY] = 0;

    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int currentX = startX;
    int currentY = startY;
    int currentDirection = rand() % 4;

    while (currentX >= 0 && currentX < 20 && currentY >= 0 && currentY < 20) {
        int nextX = currentX + directions[currentDirection][0];
        int nextY = currentY + directions[currentDirection][1];

        if (maze[nextX][nextY] == 1) {
            maze[currentX][currentY] = 0;
            currentX = nextX;
            currentY = nextY;
        } else {
            int newDirection = rand() % 4;

            while (newDirection == currentDirection || newDirection == (currentDirection + 2) % 4) {
                newDirection = rand() % 4;
            }

            currentDirection = newDirection;
        }
    }
}

//Print maze
void printMaze() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            if (maze[i][j] == 1) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    initMaze();
    generateMaze();
    printMaze();

    return 0;
}