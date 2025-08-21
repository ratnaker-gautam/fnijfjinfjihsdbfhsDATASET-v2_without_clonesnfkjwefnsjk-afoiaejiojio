//Falcon-180B DATASET v1.0 Category: Table Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10

int rollDice();
void printBoard(int board[MAX_ROWS][MAX_COLS]);

int main() {
    int board[MAX_ROWS][MAX_COLS] = {0};
    int playerPos = 0;
    int diceValue;

    srand(time(0));

    while (1) {
        system("clear");
        printBoard(board);

        diceValue = rollDice();
        playerPos = (playerPos + diceValue) % MAX_ROWS;

        if (board[playerPos][0] == 0) {
            board[playerPos][0] = 1;
        } else {
            printf("You landed on an occupied cell. Try again.\n");
            continue;
        }

        if (playerPos == MAX_ROWS - 1) {
            printf("Congratulations! You won the game.\n");
            break;
        }
    }

    return 0;
}

int rollDice() {
    return rand() % 6 + 1;
}

void printBoard(int board[MAX_ROWS][MAX_COLS]) {
    int i, j;

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}