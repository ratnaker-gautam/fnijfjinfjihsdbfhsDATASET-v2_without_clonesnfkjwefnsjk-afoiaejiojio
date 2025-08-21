//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_BINGO_CARDS 10
#define MAX_NUM_BALLS 20

typedef struct BingoCard {
    int numbers[5][5];
    int freeSpaces[5];
    int isWon;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            card->numbers[r][c] = 0;
        }
    }

    card->freeSpaces[0] = 0;
    card->freeSpaces[1] = 0;
    card->freeSpaces[2] = 0;
    card->freeSpaces[3] = 0;
    card->freeSpaces[4] = 0;
    card->isWon = 0;
}

void markBingoCard(BingoCard *card, int number) {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (card->numbers[r][c] == number) {
                card->numbers[r][c] = -1;
                card->freeSpaces[r] = 0;
            }
        }
    }
}

int checkBingoCard(BingoCard *card) {
    // Horizontal win
    for (int r = 0; r < 5; r++) {
        if (card->freeSpaces[r] == 0) {
            return 1;
        }
    }

    // Vertical win
    for (int c = 0; c < 5; c++) {
        if (card->freeSpaces[c] == 0) {
            return 1;
        }
    }

    // Diagonal win
    if (card->freeSpaces[0] == 0 && card->freeSpaces[4] == 0) {
        return 1;
    }

    // Center win
    if (card->freeSpaces[2] == 0) {
        return 1;
    }

    return 0;
}

int main() {
    BingoCard cards[MAX_NUM_BINGO_CARDS];
    int balls[MAX_NUM_BALLS];

    // Initialize cards and balls
    for (int i = 0; i < MAX_NUM_BINGO_CARDS; i++) {
        initializeBingoCard(&cards[i]);
    }

    for (int i = 0; i < MAX_NUM_BALLS; i++) {
        balls[i] = i + 1;
    }

    // Draw balls and mark cards
    srand(time(NULL));
    for (int i = 0; i < MAX_NUM_BALLS; i++) {
        int number = balls[rand() % MAX_NUM_BALLS];
        for (int j = 0; j < MAX_NUM_BINGO_CARDS; j++) {
            markBingoCard(&cards[j], number);
        }
    }

    // Check for wins
    for (int i = 0; i < MAX_NUM_BINGO_CARDS; i++) {
        if (checkBingoCard(&cards[i]) == 1) {
            printf("Bingo! Card %d won!\n", i + 1);
        }
    }

    return 0;
}