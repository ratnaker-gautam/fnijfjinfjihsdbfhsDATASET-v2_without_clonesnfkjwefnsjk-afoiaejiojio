//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5

typedef struct BingoCard {
    int numbers[NUM_ROWS][NUM_COLS];
    int bingo;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    for (int r = 0; r < NUM_ROWS; r++) {
        for (int c = 0; c < NUM_COLS; c++) {
            card->numbers[r][c] = 0;
        }
    }
    card->bingo = 0;
}

void generateBingoNumbers(BingoCard *card) {
    for (int i = 0; i < 20; i++) {
        int number = rand() % 25 + 1;
        card->numbers[rand() % NUM_ROWS][rand() % NUM_COLS] = number;
    }
}

void checkBingo(BingoCard *card) {
    for (int r = 0; r < NUM_ROWS; r++) {
        for (int c = 0; c < NUM_COLS; c++) {
            if (card->numbers[r][c] == card->bingo) {
                card->bingo = 0;
                return;
            }
        }
    }
    return;
}

int main() {
    BingoCard card;
    initializeBingoCard(&card);
    generateBingoNumbers(&card);
    checkBingo(&card);

    if (card.bingo) {
        printf("Bingo!");
    } else {
        printf("Sorry, no bingo.");
    }

    return 0;
}