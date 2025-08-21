//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_BINGO_CARDS 10
#define MAX_BALLS 100

typedef struct BingoCard {
    int numbers[5][5];
    int freeSpaces;
    int bingo;
} BingoCard;

BingoCard cards[MAX_BINGO_CARDS];

void generateBingoCard() {
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
        cards[i].freeSpaces = 24;
        for (int r = 0; r < 5; r++) {
            for (int c = 0; c < 5; c++) {
                cards[i].numbers[r][c] = rand() % MAX_BALLS + 1;
            }
        }
    }
}

void checkBingo(int ball) {
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
        for (int r = 0; r < 5; r++) {
            for (int c = 0; c < 5; c++) {
                if (cards[i].numbers[r][c] == ball && cards[i].freeSpaces == 0) {
                    cards[i].bingo = 1;
                }
            }
        }
    }
}

int main() {
    generateBingoCard();

    // Draw balls
    for (int i = 0; i < MAX_BALLS; i++) {
        int ball = rand() % MAX_BALLS + 1;
        checkBingo(ball);
    }

    // Print winning cards
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
        if (cards[i].bingo) {
            printf("Card %d won!\n", i);
        }
    }

    return 0;
}