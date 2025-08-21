//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a Bingo card
typedef struct BingoCard {
    int numbers[5][5];
    int freeSpaces;
    int linesWon;
} BingoCard;

// Function to generate a random number between 1 and 99
int generateRandomNumber() {
    return rand() % 99 + 1;
}

// Function to mark a number on a Bingo card
void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card->numbers[i][j] == number) {
                card->numbers[i][j] = -1;
            }
        }
    }
}

// Function to check if a Bingo card has won
int hasWon(BingoCard *card) {
    // Check if the card has won a line
    for (int i = 0; i < 5; i++) {
        int won = 1;
        for (int j = 0; j < 5; j++) {
            if (card->numbers[i][j] != -1) {
                won = 0;
            }
        }
        if (won) {
            card->linesWon++;
            return 1;
        }
    }

    // Check if the card has won a column
    for (int j = 0; j < 5; j++) {
        int won = 1;
        for (int i = 0; i < 5; i++) {
            if (card->numbers[i][j] != -1) {
                won = 0;
            }
        }
        if (won) {
            card->linesWon++;
            return 1;
        }
    }

    // Check if the card has won the center
    if (card->numbers[2][2] == -1) {
        card->linesWon++;
        return 1;
    }

    return 0;
}

int main() {
    // Create a Bingo card
    BingoCard card;
    card.freeSpaces = 24;
    card.linesWon = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card.numbers[i][j] = generateRandomNumber();
        }
    }

    // Mark the numbers on the card
    markNumber(&card, generateRandomNumber());
    markNumber(&card, generateRandomNumber());
    markNumber(&card, generateRandomNumber());

    // Check if the card has won
    if (hasWon(&card)) {
        printf("You have won!");
    } else {
        printf("You have not won.");
    }

    return 0;
}