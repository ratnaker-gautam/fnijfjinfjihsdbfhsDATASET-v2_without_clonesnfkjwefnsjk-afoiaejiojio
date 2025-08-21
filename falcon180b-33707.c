//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define MAX_MOVES 100

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

void printMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void generateMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

int checkMove(char maze[ROWS][COLS], int x, int y, enum Direction dir) {
    int newX = x, newY = y;

    switch (dir) {
        case UP:
            newY--;
            break;
        case DOWN:
            newY++;
            break;
        case LEFT:
            newX--;
            break;
        case RIGHT:
            newX++;
            break;
    }

    if (newX >= 0 && newX < COLS && newY >= 0 && newY < ROWS && maze[newY][newX] == '.') {
        return 1;
    }

    return 0;
}

void moveRobot(char maze[ROWS][COLS], int x, int y, enum Direction dir) {
    if (checkMove(maze, x, y, dir)) {
        switch (dir) {
            case UP:
                maze[y][x] = '.';
                maze[y - 1][x] = 'R';
                break;
            case DOWN:
                maze[y][x] = '.';
                maze[y + 1][x] = 'R';
                break;
            case LEFT:
                maze[y][x] = '.';
                maze[y][x - 1] = 'R';
                break;
            case RIGHT:
                maze[y][x] = '.';
                maze[y][x + 1] = 'R';
                break;
        }
    }
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generateMaze(maze);

    int robotX = 0, robotY = 0, moves = 0;

    while (moves < MAX_MOVES) {
        system("clear");
        printMaze(maze);
        printf("Robot is at (%d,%d)\n", robotX, robotY);

        char key;
        scanf("%c", &key);

        switch (key) {
            case 'w':
            case 'W':
                moveRobot(maze, robotX, robotY, UP);
                robotY--;
                break;
            case's':
            case 'S':
                moveRobot(maze, robotX, robotY, DOWN);
                robotY++;
                break;
            case 'a':
            case 'A':
                moveRobot(maze, robotX, robotY, LEFT);
                robotX--;
                break;
            case 'd':
            case 'D':
                moveRobot(maze, robotX, robotY, RIGHT);
                robotX++;
                break;
            case 'q':
            case 'Q':
                exit(0);
            default:
                break;
        }

        moves++;
    }

    return 0;
}