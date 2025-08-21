//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 9

typedef struct BingoCard {
    int numbers[MAX_NUM];
    int numFilled;
    int winning;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    for (int i = 0; i < MAX_NUM; i++) {
        card->numbers[i] = 0;
    }
    card->numFilled = 0;
    card->winning = 0;
}

void markBingoCard(BingoCard *card, int num) {
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->numbers[i] == num) {
            card->numbers[i] = -1;
            card->numFilled++;
        }
    }
}

int checkBingo(BingoCard *card) {
    // Vertical win
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->numbers[i] == -1 && card->numbers[i] == card->numbers[i + MAX_NUM] && card->numbers[i] == card->numbers[i + 2 * MAX_NUM]) {
            return 1;
        }
    }

    // Horizontal win
    for (int i = 0; i < MAX_NUM; i++) {
        if (card->numbers[i] == -1 && card->numbers[i] == card->numbers[i + 1] && card->numbers[i] == card->numbers[i + 2]) {
            return 1;
        }
    }

    // Diagonal win
    if (card->numbers[0] == -1 && card->numbers[MAX_NUM - 1] == -1 && card->numbers[MAX_NUM - 1] == card->numbers[MAX_NUM]) {
        return 1;
    }

    return 0;
}

int main() {
    BingoCard card;
    initializeBingoCard(&card);

    // Generate random numbers for bingo balls
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        int num = rand() % MAX_NUM + 1;
        markBingoCard(&card, num);
    }

    // Check if the card has won
    if (checkBingo(&card)) {
        printf("You have won!");
    } else {
        printf("Sorry, you have not won.");
    }

    return 0;
}