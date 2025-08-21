//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 25

typedef struct BingoCard {
    int numbers[MAX_NUM];
    int freeSpaces;
    int wins;
} BingoCard;

void generateBingoCard(BingoCard *card) {
    for (int i = 0; i < MAX_NUM; i++) {
        card->numbers[i] = rand() % MAX_NUM + 1;
    }
    card->freeSpaces = MAX_NUM - 5;
    card->wins = 0;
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
    for (int i = 0; i < 5; i++) {
        int win = 1;
        for (int j = 0; j < MAX_NUM; j++) {
            if (card->numbers[j] == -1 && card->numbers[j] != 0) {
                win = 0;
            }
        }
        if (win) {
            card->wins++;
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < MAX_NUM; i++) {
        int win = 1;
        for (int j = 0; j < 5; j++) {
            if (card->numbers[j] == -1 && card->numbers[j] != 0) {
                win = 0;
            }
        }
        if (win) {
            card->wins++;
            return 1;
        }
    }

    // Check diagonals
    int win = 1;
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->numbers[i] == -1 && card->numbers[i] != 0) {
            win = 0;
        }
    }
    if (win) {
        card->wins++;
        return 1;
    }

    return 0;
}

int main() {
    BingoCard card;
    generateBingoCard(&card);

    // Simulate game
    for (int i = 0; i < 10; i++) {
        int number = rand() % MAX_NUM + 1;
        markCard(&card, number);
        if (checkWin(&card)) {
            break;
        }
    }

    // Print winner
    printf("Congratulations! You won! You have won %d times!\n", card.wins);

    return 0;
}