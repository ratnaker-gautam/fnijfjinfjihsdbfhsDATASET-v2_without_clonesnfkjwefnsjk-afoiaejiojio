//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10

void initialize(char maze[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

int checkwin(char maze[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (maze[i][j]!= 1) {
                return 0;
            }
        }
    }
    return 1;
}

int checkmove(char maze[SIZE][SIZE], int x, int y) {
    if (maze[x][y] == 1) {
        return 0;
    } else {
        return 1;
    }
}

void printmaze(char maze[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[SIZE][SIZE];
    initialize(maze);
    int playerx = 0, playery = 0;
    while (!checkwin(maze)) {
        printmaze(maze);
        int move = 0;
        while (move == 0) {
            if (checkmove(maze, playerx, playery - 1)) {
                playery--;
                move = 1;
            } else if (checkmove(maze, playerx + 1, playery)) {
                playerx++;
                move = 1;
            } else if (checkmove(maze, playerx, playery + 1)) {
                playery++;
                move = 1;
            } else if (checkmove(maze, playerx - 1, playery)) {
                playerx--;
                move = 1;
            }
        }
        if (move == 1) {
            int i, j;
            for (i = 0; i < SIZE; i++) {
                for (j = 0; j < SIZE; j++) {
                    if (maze[i][j] == 0) {
                        maze[i][j] = 1;
                    }
                }
            }
        }
    }
    printf("Congratulations! You won!\n");
    return 0;
}