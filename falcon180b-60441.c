//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void initBoard(char board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = '.';
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void placeRandomMine(char board[SIZE][SIZE]) {
    int x, y;
    do {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (board[x][y] == '*');

    board[x][y] = '*';
}

int countAdjacentMines(char board[SIZE][SIZE], int x, int y) {
    int count = 0;
    if (x > 0 && board[x-1][y] == '*') count++;
    if (x < SIZE-1 && board[x+1][y] == '*') count++;
    if (y > 0 && board[x][y-1] == '*') count++;
    if (y < SIZE-1 && board[x][y+1] == '*') count++;
    return count;
}

void revealCell(char board[SIZE][SIZE], int x, int y) {
    if (board[x][y] == '*') {
        printf("You hit a mine! Game over.\n");
        exit(0);
    } else if (board[x][y] == '0') {
        printf("You revealed an empty cell.\n");
    } else {
        printf("You revealed a cell with %d mines adjacent.\n", countAdjacentMines(board, x, y));
    }

    board[x][y] = (board[x][y] - '0') + '0';
}

int main() {
    srand(time(NULL));
    char board[SIZE][SIZE];
    initBoard(board);
    placeRandomMine(board);

    int x = 0, y = 0;
    while (1) {
        system("clear");
        printBoard(board);
        printf("Current position: (%d,%d)\n", x, y);
        char move;
        scanf(" %c", &move);
        switch (move) {
            case 'w':
                if (y > 0 && board[x][y-1]!= '*') {
                    y--;
                } else {
                    printf("Cannot move up.\n");
                }
                break;
            case's':
                if (y < SIZE-1 && board[x][y+1]!= '*') {
                    y++;
                } else {
                    printf("Cannot move down.\n");
                }
                break;
            case 'a':
                if (x > 0 && board[x-1][y]!= '*') {
                    x--;
                } else {
                    printf("Cannot move left.\n");
                }
                break;
            case 'd':
                if (x < SIZE-1 && board[x+1][y]!= '*') {
                    x++;
                } else {
                    printf("Cannot move right.\n");
                }
                break;
            case 'r':
                revealCell(board, x, y);
                break;
            default:
                printf("Invalid command.\n");
        }
    }

    return 0;
}