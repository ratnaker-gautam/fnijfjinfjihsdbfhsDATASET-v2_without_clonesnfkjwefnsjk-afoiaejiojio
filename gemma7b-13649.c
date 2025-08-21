//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BINGO_CARDS 10
#define MAX_BALLS_PER_CARD 5

typedef struct BingoCard {
    int numbers[MAX_BALLS_PER_CARD];
    int marked[MAX_BALLS_PER_CARD];
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    for (int i = 0; i < MAX_BALLS_PER_CARD; i++) {
        card->numbers[i] = -1;
        card->marked[i] = 0;
    }
}

void drawBall(BingoCard *card) {
    int number = rand() % MAX_BALLS_PER_CARD;
    if (card->numbers[number] == -1) {
        card->numbers[number] = 0;
        card->marked[number] = 1;
    }
}

int main() {
    BingoCard cards[MAX_BINGO_CARDS];
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
        initializeBingoCard(&cards[i]);
    }

    srand(time(NULL));

    for (int round = 0; round < 10; round++) {
        for (int i = 0; i < MAX_BINGO_CARDS; i++) {
            drawBall(&cards[i]);
        }

        int winner = -1;
        for (int i = 0; i < MAX_BINGO_CARDS; i++) {
            if (cards[i].marked[0] && cards[i].marked[1] && cards[i].marked[2] && cards[i].marked[3] && cards[i].marked[4]) {
                winner = i;
            }
        }

        if (winner != -1) {
            printf("Winner: card %d\n", winner);
        } else {
            printf("No winner\n");
        }
    }

    return 0;
}