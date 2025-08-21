//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BINGO_COLUMNS 5
#define NUM_BINGO_ROWS 5

typedef struct BingoCard {
    int numbers[NUM_BINGO_ROWS][NUM_BINGO_COLUMNS];
    int markedNumbers[NUM_BINGO_ROWS][NUM_BINGO_COLUMNS];
    int winningLines[NUM_BINGO_ROWS];
    int winningColumns[NUM_BINGO_COLUMNS];
    int winningDiag[2];
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    for (int r = 0; r < NUM_BINGO_ROWS; r++) {
        for (int c = 0; c < NUM_BINGO_COLUMNS; c++) {
            card->numbers[r][c] = 0;
            card->markedNumbers[r][c] = 0;
        }
    }

    card->winningLines[0] = -1;
    card->winningColumns[0] = -1;
    card->winningDiag[0] = -1;
    card->winningDiag[1] = -1;
}

void drawBingoNumber(BingoCard *card, int number) {
    for (int r = 0; r < NUM_BINGO_ROWS; r++) {
        for (int c = 0; c < NUM_BINGO_COLUMNS; c++) {
            if (card->numbers[r][c] == number) {
                card->markedNumbers[r][c] = 1;
            }
        }
    }
}

int checkBingo(BingoCard *card) {
    // Check winning lines
    for (int l = 0; l < NUM_BINGO_ROWS; l++) {
        if (card->winningLines[l] == 5) {
            return 1;
        }
    }

    // Check winning columns
    for (int c = 0; c < NUM_BINGO_COLUMNS; c++) {
        if (card->winningColumns[c] == 5) {
            return 1;
        }
    }

    // Check winning diagonal
    if (card->winningDiag[0] == 5 || card->winningDiag[1] == 5) {
        return 1;
    }

    return 0;
}

int main() {
    BingoCard card;
    initializeBingoCard(&card);

    // Draw some numbers
    drawBingoNumber(&card, 1);
    drawBingoNumber(&card, 3);
    drawBingoNumber(&card, 15);
    drawBingoNumber(&card, 21);
    drawBingoNumber(&card, 23);

    // Check if there's a winner
    if (checkBingo(&card)) {
        printf("Congratulations! You won!");
    } else {
        printf("Sorry, no luck this time.");
    }

    return 0;
}