//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a Bingo Card Structure
typedef struct BingoCard {
    int numbers[5][5];
    int freeSpaces;
    int numWins;
} BingoCard;

// Function to generate a random number between 1 and 100
int generateRandomNumber() {
    return rand() % 100 + 1;
}

// Function to mark a number on a bingo card
void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card->numbers[i][j] == number) {
                card->numbers[i][j] = -1;
            }
        }
    }
}

// Function to check if a card has won
int hasWon(BingoCard *card) {
    // Check rows
    for (int i = 0; i < 5; i++) {
        if (card->numbers[i][0] == -1 && card->numbers[i][1] == -1 && card->numbers[i][2] == -1 && card->numbers[i][3] == -1 && card->numbers[i][4] == -1) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < 5; j++) {
        if (card->numbers[0][j] == -1 && card->numbers[1][j] == -1 && card->numbers[2][j] == -1 && card->numbers[3][j] == -1 && card->numbers[4][j] == -1) {
            return 1;
        }
    }

    // Check diagonals
    if (card->numbers[0][0] == -1 && card->numbers[1][1] == -1 && card->numbers[2][2] == -1 && card->numbers[3][3] == -1 && card->numbers[4][4] == -1) {
        return 1;
    }

    // If none of the above conditions are met, return 0
    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo card
    BingoCard card;
    card.freeSpaces = 15;
    card.numWins = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card.numbers[i][j] = generateRandomNumber();
        }
    }

    // Draw numbers
    int numDrawn = 0;
    while (!hasWon(&card) && numDrawn < 10) {
        int number = generateRandomNumber();
        markNumber(&card, number);
        numDrawn++;
    }

    // Check if the card has won
    if (hasWon(&card)) {
        printf("You have won! Congratulations!");
        card.numWins++;
    } else {
        printf("Sorry, you have not won.");
    }

    // Print the card
    printf("\nYour bingo card:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card.numbers[i][j]);
        }
        printf("\n");
    }

    // Print the number of wins
    printf("Number of wins: %d", card.numWins);

    return 0;
}