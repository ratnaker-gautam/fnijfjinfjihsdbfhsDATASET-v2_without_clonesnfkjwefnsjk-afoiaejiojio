//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_BINGO_CARD 5
#define MAX_NUM_BALLS 20

typedef struct BingoCard {
    int numbers[MAX_NUM_BINGO_CARD];
    int marked[MAX_NUM_BINGO_CARD];
} BingoCard;

void generateBingoCard(BingoCard *card) {
    for (int i = 0; i < MAX_NUM_BINGO_CARD; i++) {
        card->numbers[i] = rand() % MAX_NUM_BALLS + 1;
    }
}

void markBingoCard(BingoCard *card, int number) {
    for (int i = 0; i < MAX_NUM_BINGO_CARD; i++) {
        if (card->numbers[i] == number) {
            card->marked[i] = 1;
        }
    }
}

int main() {
    srand(time(NULL));

    BingoCard card;
    generateBingoCard(&card);

    // Simulate drawing balls
    for (int i = 0; i < MAX_NUM_BALLS; i++) {
        int number = rand() % MAX_NUM_BALLS + 1;
        markBingoCard(&card, number);
    }

    // Check if the card has won
    int hasWon = 0;
    for (int i = 0; i < MAX_NUM_BINGO_CARD; i++) {
        if (card.marked[i] == MAX_NUM_BINGO_CARD) {
            hasWon = 1;
        }
    }

    // Print the results
    if (hasWon) {
        printf("Congratulations! You have won!");
    } else {
        printf("Sorry, you have not won.");
    }

    return 0;
}