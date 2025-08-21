//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_BINGO_CARDS 10
#define MAX_NUM_BALLS 30

typedef struct BingoCard {
    int numbers[5][5];
    int freeSpaces[25];
    int score;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            card->numbers[r][c] = 0;
        }
    }

    for (int i = 0; i < 25; i++) {
        card->freeSpaces[i] = 1;
    }

    card->score = 0;
}

void markBingoCard(BingoCard *card, int number) {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (card->numbers[r][c] == number) {
                card->freeSpaces[r * 5 + c] = 0;
            }
        }
    }
}

int checkBingoCard(BingoCard *card) {
    for (int i = 0; i < 5; i++) {
        if (card->freeSpaces[i] == 0) {
            return 1;
        }
    }

    return 0;
}

int main() {
    srand(time(NULL));

    BingoCard cards[MAX_NUM_BINGO_CARDS];
    for (int i = 0; i < MAX_NUM_BINGO_CARDS; i++) {
        initializeBingoCard(&cards[i]);
    }

    int balls[MAX_NUM_BALLS];
    for (int i = 0; i < MAX_NUM_BALLS; i++) {
        balls[i] = rand() % MAX_NUM_BALLS + 1;
    }

    for (int i = 0; i < MAX_NUM_BALLS; i++) {
        for (int j = 0; j < MAX_NUM_BINGO_CARDS; j++) {
            markBingoCard(&cards[j], balls[i]);
        }
    }

    for (int i = 0; i < MAX_NUM_BINGO_CARDS; i++) {
        if (checkBingoCard(&cards[i]) == 1) {
            cards[i].score = 1;
        }
    }

    for (int i = 0; i < MAX_NUM_BINGO_CARDS; i++) {
        if (cards[i].score == 1) {
            printf("Bingo! Player %d won!\n", i);
        }
    }

    return 0;
}