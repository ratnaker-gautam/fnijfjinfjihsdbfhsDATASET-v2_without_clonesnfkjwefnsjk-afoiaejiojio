//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BINGO_CARD_SIZE 5
#define MAX_NUMBER_OF_BALLS 20

typedef struct BingoCard {
    int numbers[MAX_BINGO_CARD_SIZE];
    int markedNumbers[MAX_BINGO_CARD_SIZE];
    int isWinner;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
    for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++) {
        card->numbers[i] = -1;
        card->markedNumbers[i] = 0;
    }
    card->isWinner = 0;
}

void generateBingoNumbers(BingoCard *card) {
    for (int i = 0; i < MAX_NUMBER_OF_BALLS; i++) {
        int number = rand() % MAX_BINGO_CARD_SIZE + 1;
        if (card->numbers[number] == -1) {
            card->numbers[number] = i + 1;
        } else {
            i--;
        }
    }
}

void markBingoNumber(BingoCard *card, int number) {
    for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++) {
        if (card->numbers[i] == number) {
            card->markedNumbers[i] = 1;
        }
    }
}

int checkBingo(BingoCard *card) {
    // Check rows
    for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++) {
        if (card->markedNumbers[i] == MAX_BINGO_CARD_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++) {
        int columnWins = 1;
        for (int j = 0; j < MAX_BINGO_CARD_SIZE; j++) {
            if (card->markedNumbers[j] != card->markedNumbers[i]) {
                columnWins = 0;
            }
        }
        if (columnWins) {
            return 1;
        }
    }

    // Check diagonals
    for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++) {
        int diagonalWins = 1;
        for (int j = 0; j < MAX_BINGO_CARD_SIZE; j++) {
            int diagonalPosition = i - j;
            if (card->markedNumbers[diagonalPosition] != card->markedNumbers[i]) {
                diagonalWins = 0;
            }
        }
        if (diagonalWins) {
            return 1;
        }
    }

    return 0;
}

int main() {
    BingoCard card;
    initializeBingoCard(&card);
    generateBingoNumbers(&card);

    // Simulate drawing balls
    for (int i = 0; i < MAX_NUMBER_OF_BALLS; i++) {
        int number = rand() % MAX_BINGO_CARD_SIZE + 1;
        markBingoNumber(&card, number);
    }

    if (checkBingo(&card)) {
        printf("Congratulations! You won!");
    } else {
        printf("Sorry, you lose.");
    }

    return 0;
}