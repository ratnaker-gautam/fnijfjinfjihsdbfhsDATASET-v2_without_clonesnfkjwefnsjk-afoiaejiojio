//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BINGO_CARD_SIZE 5
#define BINGO_CARD_LENGTH 25
#define BINGO_NUM_CARDS 25

typedef struct {
    int card[BINGO_CARD_SIZE][BINGO_CARD_SIZE];
} BingoCard;

void printBingoCard(BingoCard card) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            printf("%d ", card.card[i][j]);
        }
        printf("\n");
    }
}

void fillBingoCard(BingoCard* card) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            card->card[i][j] = rand() % BINGO_CARD_LENGTH;
        }
    }
}

int checkBingo(BingoCard* card) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        int row[BINGO_CARD_SIZE];
        int col[BINGO_CARD_SIZE];

        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            row[j] = card->card[i][j];
            col[j] = card->card[j][i];
        }

        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            if (row[j] == 0 || col[j] == 0) {
                return 0;
            }
        }
    }

    return 1;
}

int main() {
    srand(time(NULL));

    BingoCard cards[BINGO_NUM_CARDS];
    for (int i = 0; i < BINGO_NUM_CARDS; i++) {
        fillBingoCard(&cards[i]);
        printBingoCard(cards[i]);
    }

    int numCards = 0;
    while (numCards < BINGO_NUM_CARDS) {
        int cardNum = rand() % BINGO_NUM_CARDS;
        if (checkBingo(&cards[cardNum])) {
            printf("Card %d has won!\n", cardNum);
            numCards++;
        }
    }

    return 0;
}