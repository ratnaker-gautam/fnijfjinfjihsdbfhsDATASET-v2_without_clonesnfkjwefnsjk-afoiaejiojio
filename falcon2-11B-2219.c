//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Structure for Bingo Board
typedef struct {
    int board[5][5];
} BINGO_BOARD;

// Function to print the Bingo Board
void printBoard(BINGO_BOARD *board) {
    int i, j;

    printf("|");
    for (i = 0; i < 5; i++) {
        printf("---|");
    }
    printf("|\n");
    printf("| %d | %d | %d |\n", board->board[0][0], board->board[0][1], board->board[0][2]);
    printf("| %d | %d | %d |\n", board->board[1][0], board->board[1][1], board->board[1][2]);
    printf("| %d | %d | %d |\n", board->board[2][0], board->board[2][1], board->board[2][2]);
    printf("| %d | %d | %d |\n", board->board[3][0], board->board[3][1], board->board[3][2]);
    printf("| %d | %d | %d |\n", board->board[4][0], board->board[4][1], board->board[4][2]);
    printf("|");
    for (i = 0; i < 5; i++) {
        printf("---|");
    }
    printf("|\n");
}

// Function to generate random numbers
int getRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Function to simulate a Bingo game
int simulateBingo(BINGO_BOARD *board) {
    int i, j;
    int num1, num2, num3;

    // Generate 24 random numbers
    for (i = 0; i < 24; i++) {
        num1 = getRandomNumber(1, 25);
        num2 = getRandomNumber(1, 25);
        num3 = getRandomNumber(1, 25);

        // Check if the numbers form a Bingo
        if (num1 == 1 || num1 == 5 || num1 == 25) {
            board->board[num1 - 1][0] = 1;
        }
        if (num2 == 1 || num2 == 5 || num2 == 25) {
            board->board[num2 - 1][1] = 1;
        }
        if (num3 == 1 || num3 == 5 || num3 == 25) {
            board->board[num3 - 1][2] = 1;
        }

        // Check for a Bingo
        if (board->board[0][0] == 1 && board->board[0][1] == 1 && board->board[0][2] == 1) {
            return 1;
        }
        if (board->board[1][0] == 1 && board->board[1][1] == 1 && board->board[1][2] == 1) {
            return 1;
        }
        if (board->board[2][0] == 1 && board->board[2][1] == 1 && board->board[2][2] == 1) {
            return 1;
        }
        if (board->board[3][0] == 1 && board->board[3][1] == 1 && board->board[3][2] == 1) {
            return 1;
        }
        if (board->board[4][0] == 1 && board->board[4][1] == 1 && board->board[4][2] == 1) {
            return 1;
        }
    }

    return 0;
}

int main() {
    BINGO_BOARD board;
    int i, j;

    srand(time(NULL));

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            board.board[i][j] = 0;
        }
    }

    printBoard(&board);

    for (i = 0; i < 24; i++) {
        simulateBingo(&board);
        printBoard(&board);
    }

    return 0;
}