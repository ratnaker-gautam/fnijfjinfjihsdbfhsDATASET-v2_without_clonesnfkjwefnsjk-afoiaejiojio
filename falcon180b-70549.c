//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10

void initBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board[i][j] = '.';
        }
    }
}

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void placeShip(char board[BOARD_SIZE][BOARD_SIZE], int shipSize, int x, int y) {
    board[y][x] = 'S';
    if (shipSize > 1) {
        board[y][x + 1] = 'S';
    }
}

int main() {
    srand(time(NULL));

    char board[BOARD_SIZE][BOARD_SIZE];
    initBoard(board);

    int numShips = rand() % 6 + 1;
    int shipSizes[numShips];
    for (int i = 0; i < numShips; ++i) {
        shipSizes[i] = rand() % 4 + 1;
    }

    for (int i = 0; i < numShips; ++i) {
        int x = rand() % BOARD_SIZE;
        int y = rand() % BOARD_SIZE;
        while (board[y][x]!= '.') {
            x = rand() % BOARD_SIZE;
            y = rand() % BOARD_SIZE;
        }
        placeShip(board, shipSizes[i], x, y);
    }

    int shipsSunk = 0;
    while (shipsSunk < numShips) {
        printBoard(board);
        int x, y;
        printf("Enter the coordinates to attack: ");
        scanf("%d %d", &x, &y);

        if (board[y][x] == 'S') {
            printf("Hit! ");
            shipsSunk++;
        } else {
            printf("Miss. ");
        }
    }

    printf("You sunk all the ships in %d turns.\n", shipsSunk);

    return 0;
}