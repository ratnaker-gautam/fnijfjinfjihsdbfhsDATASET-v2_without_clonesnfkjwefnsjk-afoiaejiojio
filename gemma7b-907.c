//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_BINGO_CARDS 10

struct BingoCard {
    int numbers[5][5];
    int freeSpaces;
    int isWinner;
};

void initializeBingoCard(struct BingoCard *card) {
    card->freeSpaces = 24;
    card->isWinner = 0;
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            card->numbers[r][c] = 0;
        }
    }
}

void generateBingoNumbers(struct BingoCard *card) {
    int numDrawn = 0;
    while (card->freeSpaces > 0) {
        int number = rand() % 90 + 1;
        if (card->numbers[number / 5][number % 5] == 0) {
            card->numbers[number / 5][number % 5] = 1;
            numDrawn++;
        }
    }
    card->freeSpaces = numDrawn;
}

void checkBingo(struct BingoCard *card) {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (card->numbers[r][c] == 1) {
                if (r == 0 || r == 2) {
                    card->isWinner = 1;
                } else if (c == 0 || c == 2) {
                    card->isWinner = 1;
                } else if (card->numbers[0][c] == 1 && card->numbers[2][c] == 1) {
                    card->isWinner = 1;
                }
            }
        }
    }
}

int main() {
    struct BingoCard cards[MAX_NUM_BINGO_CARDS];
    for (int i = 0; i < MAX_NUM_BINGO_CARDS; i++) {
        initializeBingoCard(&cards[i]);
    }

    srand(time(NULL));

    for (int round = 0; round < 10; round++) {
        for (int i = 0; i < MAX_NUM_BINGO_CARDS; i++) {
            generateBingoNumbers(&cards[i]);
            checkBingo(&cards[i]);
            if (cards[i].isWinner) {
                printf("Bingo! Card %d won!\n", i + 1);
            }
        }
    }

    return 0;
}