//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX_BINGO_CARD_SIZE 5

typedef struct BingoCard {
    int numbers[MAX_BINGO_CARD_SIZE];
    int freeSpaces;
    int isWinner;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    card->freeSpaces = MAX_BINGO_CARD_SIZE;
    card->isWinner = 0;
    for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++) {
        card->numbers[i] = 0;
    }
}

void markBingoCard(BingoCard *card, int number) {
    for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++) {
        if (card->numbers[i] == number) {
            card->numbers[i] = -1;
            card->freeSpaces--;
        }
    }
}

int checkBingoCard(BingoCard *card) {
    // Check rows
    for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++) {
        if (card->numbers[i] == -1) {
            if (card->numbers[i] == card->numbers[i + 1] && card->numbers[i] == card->numbers[i + 2] && card->numbers[i] == card->numbers[i + 3] && card->numbers[i] == card->numbers[i + 4]) {
                return 1;
            }
        }
    }

    // Check columns
    for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++) {
        if (card->numbers[i] == -1) {
            if (card->numbers[i] == card->numbers[i + MAX_BINGO_CARD_SIZE] && card->numbers[i] == card->numbers[i + 2 * MAX_BINGO_CARD_SIZE] && card->numbers[i] == card->numbers[i + 3 * MAX_BINGO_CARD_SIZE] && card->numbers[i] == card->numbers[i + 4 * MAX_BINGO_CARD_SIZE]) {
                return 1;
            }
        }
    }

    // Check diagonals
    if (card->numbers[0] == -1 && card->numbers[MAX_BINGO_CARD_SIZE - 1] == -1 && card->numbers[MAX_BINGO_CARD_SIZE - 1] == card->numbers[MAX_BINGO_CARD_SIZE - 2] && card->numbers[MAX_BINGO_CARD_SIZE - 1] == card->numbers[MAX_BINGO_CARD_SIZE - 3]) {
        return 1;
    }

    return 0;
}

int main() {
    BingoCard card;
    initializeBingoCard(&card);

    markBingoCard(&card, 1);
    markBingoCard(&card, 2);
    markBingoCard(&card, 3);
    markBingoCard(&card, 4);
    markBingoCard(&card, 5);

    if (checkBingoCard(&card)) {
        printf("You won!");
    } else {
        printf("Sorry, you lose.");
    }

    return 0;
}