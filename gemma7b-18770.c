//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BINGO_CARDS 10

typedef struct BingoCard {
    int numbers[5][5];
    int freeSpaces[25];
    int wins;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card->numbers[i][j] = 0;
        }
    }

    for (int i = 0; i < 25; i++) {
        card->freeSpaces[i] = 1;
    }

    card->wins = 0;
}

void markBingoCard(BingoCard *card, int number) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card->numbers[i][j] == number) {
                card->freeSpaces[i * 5 + j] = 0;
            }
        }
    }
}

int checkBingoCard(BingoCard *card) {
    // Check rows
    for (int i = 0; i < 5; i++) {
        if (card->freeSpaces[i * 5] == 0) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < 5; j++) {
        if (card->freeSpaces[j] == 0) {
            return 1;
        }
    }

    // Check diagonals
    if (card->freeSpaces[0] == 0 && card->freeSpaces[6] == 0) {
        return 1;
    }

    if (card->freeSpaces[12] == 0 && card->freeSpaces[18] == 0) {
        return 1;
    }

    return 0;
}

int main() {
    BingoCard cards[MAX_BINGO_CARDS];

    // Initialize cards
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
        initializeBingoCard(&cards[i]);
    }

    // Draw numbers
    for (int i = 0; i < 100; i++) {
        int number = rand() % 25 + 1;

        // Mark cards
        for (int j = 0; j < MAX_BINGO_CARDS; j++) {
            markBingoCard(&cards[j], number);
        }

        // Check for wins
        for (int j = 0; j < MAX_BINGO_CARDS; j++) {
            if (checkBingoCard(&cards[j]) == 1) {
                cards[j].wins++;
            }
        }
    }

    // Print winner statistics
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
        printf("Card %d won %d times.\n", i + 1, cards[i].wins);
    }

    return 0;
}