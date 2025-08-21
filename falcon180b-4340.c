//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

char maze[SIZE][SIZE];
int startX, startY, endX, endY;
int robotX, robotY;

void generateMaze() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    startX = rand() % SIZE;
    startY = rand() % SIZE;
    endX = rand() % SIZE;
    endY = rand() % SIZE;
    while (maze[startX][startY] || maze[endX][endY]) {
        startX = rand() % SIZE;
        startY = rand() % SIZE;
        endX = rand() % SIZE;
        endY = rand() % SIZE;
    }
    maze[startX][startY] = 2;
    maze[endX][endY] = 3;
}

void printMaze() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c", maze[i][j] == 1? '#' : '.');
        }
        printf("\n");
    }
}

void moveRobot(int dx, int dy) {
    int nx = robotX + dx;
    int ny = robotY + dy;
    if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && maze[nx][ny]!= 1) {
        robotX = nx;
        robotY = ny;
    }
}

int main() {
    generateMaze();
    printMaze();

    while (robotX!= endX || robotY!= endY) {
        int dir = rand() % 4;
        switch (dir) {
            case 0:
                moveRobot(0, 1);
                break;
            case 1:
                moveRobot(1, 0);
                break;
            case 2:
                moveRobot(0, -1);
                break;
            case 3:
                moveRobot(-1, 0);
                break;
        }
        printMaze();
        usleep(100000);
    }

    printf("Congratulations! You reached the end!\n");
    return 0;
}