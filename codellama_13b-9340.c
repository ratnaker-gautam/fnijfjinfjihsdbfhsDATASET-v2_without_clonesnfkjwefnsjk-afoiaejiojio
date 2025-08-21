//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 5
#define CARD_SIZE 5
#define NUM_BINGO_CARDS 10

typedef struct {
    char numbers[CARD_SIZE][CARD_SIZE];
} BingoCard;

void printBingoCard(BingoCard* card) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            printf("%s ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

void fillBingoCard(BingoCard* card) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card->numbers[i][j] = (char)(rand() % 10 + 1 + '0');
        }
    }
}

void drawBingo(BingoCard* cards, int numCards) {
    int drawnNumber;
    int cardIndex;

    srand(time(NULL));

    for (int i = 0; i < CARD_SIZE * CARD_SIZE; i++) {
        drawnNumber = rand() % 10 + 1;
        for (int j = 0; j < numCards; j++) {
            cardIndex = rand() % numCards;
            if (strchr(cards[cardIndex].numbers[i / CARD_SIZE][i % CARD_SIZE], drawnNumber) != NULL) {
                printf("Bingo! Card %d has the number %d!\n", cardIndex, drawnNumber);
            }
        }
    }
}

int main() {
    BingoCard cards[NUM_BINGO_CARDS];

    for (int i = 0; i < NUM_BINGO_CARDS; i++) {
        fillBingoCard(&cards[i]);
        printBingoCard(&cards[i]);
    }

    drawBingo(cards, NUM_BINGO_CARDS);

    return 0;
}