//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5

struct BingoBoard {
    int board[NUM_ROWS][NUM_COLS];
};

void initializeBoard(struct BingoBoard* board) {
    srand(time(NULL));

    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            board->board[i][j] = rand() % 75 + 1;
        }
    }
}

void printBoard(struct BingoBoard* board) {
    printf("|");
    for (int i = 0; i < NUM_ROWS; i++) {
        printf(" %d |", i + 1);
    }
    printf("|\n");

    for (int i = 0; i < NUM_ROWS; i++) {
        printf("| ");
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", board->board[i][j]);
        }
        printf("|\n");
    }
}

void drawNum(struct BingoBoard* board, int num) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (board->board[i][j] == num) {
                board->board[i][j] = -1;
                break;
            }
        }
    }
}

int checkWin(struct BingoBoard* board) {
    int numRowsWon = 0;

    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (board->board[i][j]!= -1) {
                return 0;
            }
        }
        numRowsWon++;
    }

    return numRowsWon;
}

int main() {
    struct BingoBoard board;
    initializeBoard(&board);

    int numDraws = 0;
    int numWins = 0;

    while (1) {
        drawNum(&board, rand() % 75 + 1);
        numDraws++;

        if (checkWin(&board) == NUM_ROWS) {
            numWins++;
            printf("BINGO!\n");
            break;
        }
    }

    printf("Number of games played: %d\n", numDraws);
    printf("Number of wins: %d\n", numWins);

    return 0;
}