//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 75
#define BOARD_SIZE 5

typedef struct {
    int num;
    int marked;
} BingoSquare;

typedef struct {
    BingoSquare squares[BOARD_SIZE][BOARD_SIZE];
} BingoBoard;

void initBoard(BingoBoard *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->squares[i][j].num = (i * 5) + j + 1;
            board->squares[i][j].marked = 0;
        }
    }
}

void printBoard(BingoBoard *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%2d ", board->squares[i][j].num);
        }
        printf("\n");
    }
}

int isWinner(BingoBoard *board) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->squares[i][j].marked) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->squares[j][i].marked) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->squares[i][i].marked) {
            count1++;
        }
        if (board->squares[i][BOARD_SIZE - 1 - i].marked) {
            count2++;
        }
    }
    if (count1 == BOARD_SIZE || count2 == BOARD_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo board
    BingoBoard board;
    initBoard(&board);

    // Draw numbers until someone wins
    int drawnNumbers[MAX_NUM];
    int numDrawn = 0;
    while (numDrawn < MAX_NUM) {
        // Draw a random number
        int num = rand() % MAX_NUM + 1;

        // Check if the number has already been drawn
        int found = 0;
        for (int i = 0; i < numDrawn; i++) {
            if (drawnNumbers[i] == num) {
                found = 1;
                break;
            }
        }

        // If the number has not been drawn, add it to the list of drawn numbers and mark it on the board
        if (!found) {
            drawnNumbers[numDrawn] = num;
            numDrawn++;

            for (int i = 0; i < BOARD_SIZE; i++) {
                for (int j = 0; j < BOARD_SIZE; j++) {
                    if (board.squares[i][j].num == num) {
                        board.squares[i][j].marked = 1;
                    }
                }
            }

            // Check if someone has won
            if (isWinner(&board)) {
                printf("Winner!\n");
                printBoard(&board);
                return 0;
            }
        }
    }

    // No one won
    printf("No winner.\n");
    return 0;
}