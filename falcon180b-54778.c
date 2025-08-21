//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20

void generateMaze(char maze[SIZE][SIZE]);
void printMaze(char maze[SIZE][SIZE]);
void findRoute(char maze[SIZE][SIZE]);

int main() {
    srand(time(NULL));
    char maze[SIZE][SIZE];
    generateMaze(maze);
    printMaze(maze);
    findRoute(maze);
    return 0;
}

void generateMaze(char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i % 2 == 0 && j % 2 == 0) || (i % 2 == 1 && j % 2 == 1)) {
                maze[i][j] = 'X';
            } else {
                maze[i][j] = '.';
            }
        }
    }
}

void printMaze(char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void findRoute(char maze[SIZE][SIZE]) {
    int startX = rand() % SIZE;
    int startY = rand() % SIZE;
    int endX = rand() % SIZE;
    int endY = rand() % SIZE;

    while (maze[startX][startY]!= '.' || maze[endX][endY]!= '.') {
        generateMaze(maze);
    }

    int path[100][2];
    int pathIndex = 0;
    path[pathIndex][0] = startX;
    path[pathIndex][1] = startY;

    while (pathIndex > 0) {
        int currentX = path[pathIndex - 1][0];
        int currentY = path[pathIndex - 1][1];
        int nextX, nextY;

        if (currentX > endX) {
            nextX = currentX - 1;
        } else if (currentX < endX) {
            nextX = currentX + 1;
        } else {
            nextX = currentX;
        }

        if (currentY > endY) {
            nextY = currentY - 1;
        } else if (currentY < endY) {
            nextY = currentY + 1;
        } else {
            nextY = currentY;
        }

        if (maze[nextX][nextY] == '.') {
            path[pathIndex][0] = nextX;
            path[pathIndex][1] = nextY;
            pathIndex++;
        } else {
            pathIndex--;
        }
    }

    printf("Path: ");
    for (int i = pathIndex - 1; i >= 0; i--) {
        printf("%d %d ", path[i][0], path[i][1]);
    }
    printf("\n");
}