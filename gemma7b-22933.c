//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5

typedef struct BingoCard {
    int numbers[NUM_ROWS][NUM_COLS];
    int freeSpaces;
    int wins;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    card->freeSpaces = NUM_ROWS * NUM_COLS;
    card->wins = 0;
    for (int r = 0; r < NUM_ROWS; r++) {
        for (int c = 0; c < NUM_COLS; c++) {
            card->numbers[r][c] = -1;
        }
    }
}

void markBingoCard(BingoCard *card, int number) {
    for (int r = 0; r < NUM_ROWS; r++) {
        for (int c = 0; c < NUM_COLS; c++) {
            if (card->numbers[r][c] == number) {
                card->numbers[r][c] = 0;
                card->freeSpaces--;
            }
        }
    }
}

int checkBingoCard(BingoCard *card) {
    // Check rows
    for (int r = 0; r < NUM_ROWS; r++) {
        if (card->numbers[r][0] == card->numbers[r][1] &&
            card->numbers[r][0] == card->numbers[r][2] &&
            card->numbers[r][0] == card->numbers[r][3] &&
            card->numbers[r][0] == card->numbers[r][4]) {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < NUM_COLS; c++) {
        if (card->numbers[0][c] == card->numbers[1][c] &&
            card->numbers[0][c] == card->numbers[2][c] &&
            card->numbers[0][c] == card->numbers[3][c] &&
            card->numbers[0][c] == card->numbers[4][c]) {
            return 1;
        }
    }

    // Check diagonals
    if (card->numbers[0][0] == card->numbers[1][1] &&
        card->numbers[0][0] == card->numbers[2][2] &&
        card->numbers[0][0] == card->numbers[3][3] &&
        card->numbers[0][0] == card->numbers[4][4]) {
        return 1;
    }

    // If no wins, return 0
    return 0;
}

int main() {
    BingoCard card;
    initializeBingoCard(&card);

    // Generate some numbers
    int numbers[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Draw numbers
    for (int i = 0; i < 10; i++) {
        markBingoCard(&card, numbers[i]);
    }

    // Check if the card has won
    if (checkBingoCard(&card)) {
        printf("You have won!");
    } else {
        printf("Sorry, you have not won.");
    }

    return 0;
}