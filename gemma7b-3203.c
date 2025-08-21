//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define NUM_BALLS 10

typedef struct BingoCard {
    int numbers[BINGO_SIZE];
    int freeSpace;
    int isWinner;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        card->numbers[i] = 0;
    }
    card->freeSpace = -1;
    card->isWinner = 0;
}

void markBingoCard(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card->numbers[i] == number) {
            card->numbers[i] = -1;
            card->freeSpace = i;
        }
    }
}

int checkBingoCard(BingoCard *card) {
    // Check if the card has won
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card->numbers[i] == -1) {
            if (i == card->freeSpace) {
                return 1;
            }
        }
    }

    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo card
    BingoCard card;
    initializeBingoCard(&card);

    // Draw the balls
    int balls[NUM_BALLS];
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i] = rand() % BINGO_SIZE + 1;
    }

    // Mark the card
    for (int i = 0; i < NUM_BALLS; i++) {
        markBingoCard(&card, balls[i]);
    }

    // Check if the card has won
    if (checkBingoCard(&card)) {
        printf("You have won!\n");
    } else {
        printf("You have not won.\n");
    }

    return 0;
}