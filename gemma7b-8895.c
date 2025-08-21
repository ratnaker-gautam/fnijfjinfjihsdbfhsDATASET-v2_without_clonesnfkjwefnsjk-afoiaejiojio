//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 25

typedef struct BingoCard {
    int numbers[MAX_NUM];
    int freeSpaces;
    int wins;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    card->freeSpaces = MAX_NUM;
    card->wins = 0;
    for (int i = 0; i < MAX_NUM; i++) {
        card->numbers[i] = 0;
    }
}

void markCard(BingoCard *card, int number) {
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->numbers[i] == number) {
            card->numbers[i] = -1;
            card->freeSpaces--;
        }
    }
}

int checkWin(BingoCard *card) {
    // Check rows
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->numbers[i] == -1) {
            for (int j = 0; j < MAX_NUM; j++) {
                if (i != j && card->numbers[j] == -1) {
                    return 1;
                }
            }
        }
    }

    // Check columns
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->numbers[i] == -1) {
            for (int j = 0; j < MAX_NUM; j++) {
                if (i != j && card->numbers[j] == -1) {
                    return 1;
                }
            }
        }
    }

    // Check diagonals
    if (card->numbers[0] == -1 && card->numbers[5] == -1 && card->numbers[10] == -1) {
        return 1;
    }

    return 0;
}

int main() {
    BingoCard card;
    initializeBingoCard(&card);

    // Draw numbers
    for (int i = 0; i < 10; i++) {
        int number = rand() % MAX_NUM + 1;
        markCard(&card, number);
    }

    // Check if won
    if (checkWin(&card)) {
        printf("You won!\n");
        card.wins++;
    } else {
        printf("Sorry, you lost.\n");
    }

    return 0;
}