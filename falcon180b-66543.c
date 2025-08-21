//Falcon-180B DATASET v1.0 Category: Table Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10

void initBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '.';
        }
    }
}

void drawBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void placeShip(char board[SIZE][SIZE], int row, int col, char shipSize) {
    board[row][col] = shipSize;
}

int main() {
    srand(time(NULL));
    char board[SIZE][SIZE];
    initBoard(board);

    int playerRow = 0;
    int playerCol = 0;
    int computerRow = 0;
    int computerCol = 0;
    int shipSize = 2;

    while (1) {
        system("clear");
        drawBoard(board);

        printf("\nPlayer's Turn\n");
        printf("Enter row (1-%d): ", SIZE - 1);
        scanf("%d", &playerRow);
        printf("Enter column (1-%d): ", SIZE - 1);
        scanf("%d", &playerCol);

        if (board[playerRow - 1][playerCol - 1]!= '.') {
            printf("\nInvalid move. Try again.\n");
            continue;
        }

        placeShip(board, playerRow - 1, playerCol - 1, shipSize);

        int hit = 0;
        while (!hit) {
            int computerRow = rand() % SIZE;
            int computerCol = rand() % SIZE;

            if (board[computerRow][computerCol] == '.') {
                board[computerRow][computerCol] = 'X';
                hit = 1;
            }
        }

        if (hit) {
            printf("\nYou sunk the computer's ship!\n");
        } else {
            printf("\nYou missed.\n");
        }

        if (checkWin(board)) {
            printf("\nYou win!\n");
            break;
        }

        system("sleep 1");
    }

    return 0;
}

int checkWin(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == '.') {
                return 0;
            }
        }
    }
    return 1;
}