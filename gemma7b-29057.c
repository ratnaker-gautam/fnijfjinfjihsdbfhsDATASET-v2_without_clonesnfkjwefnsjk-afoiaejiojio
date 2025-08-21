//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Bingo Card
typedef struct BingoCard {
    int numbers[5][5];
    int freeSpaces;
    int wins;
} BingoCard;

// Function to generate a random number between 1 and 99
int generateRandomNumber() {
    return rand() % 99 + 1;
}

// Function to mark a number on the bingo card
void markNumber(BingoCard *card, int number) {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (card->numbers[r][c] == number) {
                card->numbers[r][c] = -1;
            }
        }
    }
}

// Function to check if a bingo card has won
int checkWin(BingoCard *card) {
    // Check rows
    for (int r = 0; r < 5; r++) {
        if (card->numbers[r][0] == -1 && card->numbers[r][1] == -1 && card->numbers[r][2] == -1 && card->numbers[r][3] == -1 && card->numbers[r][4] == -1) {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < 5; c++) {
        if (card->numbers[0][c] == -1 && card->numbers[1][c] == -1 && card->numbers[2][c] == -1 && card->numbers[3][c] == -1 && card->numbers[4][c] == -1) {
            return 1;
        }
    }

    // Check diagonals
    if (card->numbers[0][0] == -1 && card->numbers[1][1] == -1 && card->numbers[2][2] == -1 && card->numbers[3][3] == -1 && card->numbers[4][4] == -1) {
        return 1;
    }

    // If no wins, return 0
    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo card
    BingoCard card;
    card.freeSpaces = 15;
    card.wins = 0;
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            card.numbers[r][c] = generateRandomNumber();
        }
    }

    // Draw numbers
    int drawnNumbers[100];
    int drawnNumberIndex = 0;
    for (int i = 0; i < 100; i++) {
        drawnNumbers[i] = generateRandomNumber();
    }

    // Mark numbers on the bingo card
    for (int i = 0; i < 100; i++) {
        markNumber(&card, drawnNumbers[i]);
    }

    // Check if the bingo card has won
    if (checkWin(&card) == 1) {
        printf("Congratulations! You have won!");
    } else {
        printf("Sorry, you have not won.");
    }

    return 0;
}