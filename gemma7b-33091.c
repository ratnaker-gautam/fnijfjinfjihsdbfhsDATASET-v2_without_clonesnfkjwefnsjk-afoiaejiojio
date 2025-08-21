//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BALLS 20
#define MAX_BINGO_CARDS 10

typedef struct BingoCard {
    int numbers[5][5];
    int freeSpaces;
    int isWon;
} BingoCard;

void generateBingoCard(BingoCard *card);
void drawBall(BingoCard *card);
int main() {

    BingoCard cards[MAX_BINGO_CARDS];
    int i;

    // Generate cards
    for (i = 0; i < MAX_BINGO_CARDS; i++) {
        generateBingoCard(&cards[i]);
    }

    // Draw balls
    for (i = 0; i < MAX_BALLS; i++) {
        drawBall(&cards[0]);
    }

    // Check if anyone won
    for (i = 0; i < MAX_BINGO_CARDS; i++) {
        if (cards[i].isWon) {
            printf("Congratulations! You won!\n");
        }
    }

    return 0;
}

void generateBingoCard(BingoCard *card) {
    int i, j;

    // Randomly fill the card
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            card->numbers[i][j] = rand() % 90 + 1;
        }
    }

    // Set the number of free spaces
    card->freeSpaces = 25 - 5 * 5;

    // Mark the card as not won
    card->isWon = 0;
}

void drawBall(BingoCard *card) {
    int number = rand() % 90 + 1;

    // Check if the number is on the card
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card->numbers[i][j] == number) {
                card->numbers[i][j] = -1;
                card->freeSpaces--;
            }
        }
    }

    // If the card is won, mark it as such
    if (card->freeSpaces == 0) {
        card->isWon = 1;
    }
}