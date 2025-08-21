//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BINGO_CARDS 10
#define MAX_BALLS_PER_CARD 5

typedef struct BingoCard {
    int balls[MAX_BALLS_PER_CARD];
    int numBalls;
    int isWon;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    card->numBalls = 0;
    card->isWon = 0;
    for (int i = 0; i < MAX_BALLS_PER_CARD; i++) {
        card->balls[i] = 0;
    }
}

void addBallToBingoCard(BingoCard *card, int ballNumber) {
    card->balls[card->numBalls++] = ballNumber;
}

int checkBingoCard(BingoCard *card) {
    for (int i = 0; i < card->numBalls; i++) {
        if (card->balls[i] == card->numBalls) {
            return 1;
        }
    }
    return 0;
}

int main() {
    BingoCard cards[MAX_BINGO_CARDS];
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
        initializeBingoCard(&cards[i]);
    }

    // Simulate drawing balls
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        int ballNumber = rand() % MAX_BALLS_PER_CARD + 1;
        for (int j = 0; j < MAX_BINGO_CARDS; j++) {
            addBallToBingoCard(&cards[j], ballNumber);
        }
    }

    // Check if any cards have won
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
        if (checkBingoCard(&cards[i]) == 1) {
            printf("Card %d has won!\n", i);
        }
    }

    return 0;
}