//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 10

typedef struct BingoCard {
    int numbers[MAX_NUM];
    int markedNumbers[MAX_NUM];
    int wins;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    for (int i = 0; i < MAX_NUM; i++) {
        card->numbers[i] = -1;
        card->markedNumbers[i] = 0;
    }
    card->wins = 0;
}

void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->numbers[i] == number) {
            card->markedNumbers[i] = 1;
        }
    }
}

int checkWin(BingoCard *card) {
    // Check rows
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->markedNumbers[i] == 5) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < MAX_NUM; i++) {
        int columnWins = 0;
        for (int j = 0; j < MAX_NUM; j++) {
            if (card->markedNumbers[j] == 1 && card->numbers[j] == card->numbers[i]) {
                columnWins++;
            }
        }
        if (columnWins == 5) {
            return 1;
        }
    }

    // Check diagonals
    if (card->markedNumbers[0] == 1 && card->markedNumbers[4] == 1 && card->markedNumbers[8] == 1) {
        return 1;
    }
    if (card->markedNumbers[2] == 1 && card->markedNumbers[5] == 1 && card->markedNumbers[8] == 1) {
        return 1;
    }

    return 0;
}

int main() {
    BingoCard card;
    initializeBingoCard(&card);

    // Simulate drawing numbers
    for (int i = 0; i < 20; i++) {
        int number = rand() % MAX_NUM + 1;
        markNumber(&card, number);
    }

    // Check if the player won
    if (checkWin(&card)) {
        printf("Congratulations! You won!");
    } else {
        printf("Sorry, you lose.");
    }

    return 0;
}