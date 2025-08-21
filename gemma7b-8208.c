//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 99
#define MAX_BINGO 5

typedef struct BingoCard {
    int numbers[MAX_NUM];
    int numCards;
} BingoCard;

void generateBingoCard(BingoCard *card) {
    srand(time(NULL));
    for (int i = 0; i < card->numCards; i++) {
        for (int j = 0; j < MAX_NUM; j++) {
            card->numbers[j] = rand() % MAX_NUM + 1;
        }
    }
}

void checkBingo(BingoCard *card, int number) {
    for (int i = 0; i < card->numCards; i++) {
        for (int j = 0; j < MAX_NUM; j++) {
            if (card->numbers[j] == number) {
                card->numbers[j] = -1;
            }
        }
    }
}

int main() {
    BingoCard card;
    card.numCards = MAX_BINGO;
    generateBingoCard(&card);

    int number;
    printf("Enter a number: ");
    scanf("%d", &number);

    checkBingo(&card, number);

    int bingo = 0;
    for (int i = 0; i < card.numCards; i++) {
        for (int j = 0; j < MAX_NUM; j++) {
            if (card.numbers[j] == -1) {
                bingo = 1;
            }
        }
    }

    if (bingo) {
        printf("Bingo!\n");
    } else {
        printf("No bingo.\n");
    }

    return 0;
}