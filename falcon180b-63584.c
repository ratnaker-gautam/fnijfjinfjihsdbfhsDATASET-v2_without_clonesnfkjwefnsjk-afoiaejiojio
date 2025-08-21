//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ROWS 10
#define COLS 20
#define MAX_STEPS 100

char maze[ROWS][COLS] = {
    "                                                 ",
    "                                                 ",
    "                                                 ",
    "                                                 ",
    "                                                 ",
    "                                                 ",
    "                                                 ",
    "                                                 ",
    "                                                 ",
    "                                                 "
};

int playerRow, playerCol;
int steps;
bool gameOver;

void initMaze() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
    playerRow = 0;
    playerCol = 0;
    steps = 0;
    gameOver = false;
}

void printMaze() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(int dir) {
    int newRow = playerRow;
    int newCol = playerCol;

    switch (dir) {
        case 1: // up
            newRow--;
            break;
        case 2: // down
            newRow++;
            break;
        case 3: // left
            newCol--;
            break;
        case 4: // right
            newCol++;
            break;
    }

    if (maze[newRow][newCol] == '.') {
        playerRow = newRow;
        playerCol = newCol;
    }
}

int main() {
    srand(time(NULL));
    initMaze();

    while (!gameOver) {
        printMaze();
        printf("Steps: %d\n", steps);

        char choice;
        scanf(" %c", &choice);

        switch (choice) {
            case 'w':
            case 'W':
                movePlayer(1);
                break;
            case's':
            case 'S':
                movePlayer(2);
                break;
            case 'a':
            case 'A':
                movePlayer(3);
                break;
            case 'd':
            case 'D':
                movePlayer(4);
                break;
            default:
                break;
        }

        if (steps >= MAX_STEPS) {
            gameOver = true;
        }
    }

    return 0;
}