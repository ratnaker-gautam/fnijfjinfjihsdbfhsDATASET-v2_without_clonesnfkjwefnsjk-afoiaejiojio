//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

typedef struct BingoCard {
    int numbers[MAX];
    int cards[MAX];
    int freeSpaces;
    int winner;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    card->freeSpaces = MAX;
    card->winner = 0;
    for (int i = 0; i < MAX; i++) {
        card->numbers[i] = 0;
        card->cards[i] = 0;
    }
}

void markBingoCard(BingoCard *card, int number) {
    for (int i = 0; i < MAX; i++) {
        if (card->numbers[i] == number) {
            card->cards[i] = 1;
            card->freeSpaces--;
        }
    }
}

int checkBingoCard(BingoCard *card) {
    for (int i = 0; i < MAX; i++) {
        if (card->cards[i] == 1) {
            return 1;
        }
    }
    return 0;
}

int main() {
    BingoCard card;
    initializeBingoCard(&card);

    // Generate some random numbers
    for (int i = 0; i < 10; i++) {
        int number = rand() % MAX;
        markBingoCard(&card, number);
    }

    // Check if the card is winner
    if (checkBingoCard(&card)) {
        printf("You are winner!");
    } else {
        printf("Sorry, you are not winner!");
    }

    return 0;
}