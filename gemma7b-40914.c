//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 9

typedef struct BingoCard {
    int numbers[MAX_NUM];
    int marked[MAX_NUM];
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    for (int i = 0; i < MAX_NUM; i++) {
        card->numbers[i] = -1;
        card->marked[i] = 0;
    }
}

void fillBingoCard(BingoCard *card) {
    srand(time(NULL));
    for (int i = 0; i < MAX_NUM; i++) {
        card->numbers[i] = rand() % MAX_NUM + 1;
    }
}

void markBingoCard(BingoCard *card, int number) {
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->numbers[i] == number) {
            card->marked[i] = 1;
        }
    }
}

int checkBingo(BingoCard *card) {
    // Check rows
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->marked[i] == 5) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < MAX_NUM; j++) {
        int columnWins = 0;
        for (int i = 0; i < MAX_NUM; i++) {
            if (card->marked[i] == 1 && card->numbers[i] == card->numbers[j]) {
                columnWins++;
            }
        }
        if (columnWins == 5) {
            return 1;
        }
    }

    // Check diagonals
    if (card->marked[0] == 1 && card->marked[4] == 1 && card->marked[8] == 1) {
        return 1;
    }

    return 0;
}

int main() {
    BingoCard card;
    initializeBingoCard(&card);
    fillBingoCard(&card);

    // Simulate drawing numbers
    for (int i = 0; i < 20; i++) {
        int number = rand() % MAX_NUM + 1;
        markBingoCard(&card, number);

        // Check if the player has won
        if (checkBingo(&card)) {
            printf("Congratulations! You have won!");
            break;
        }
    }

    if (!checkBingo(&card)) {
        printf("Sorry, you have not won.");
    }

    return 0;
}