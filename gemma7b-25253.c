//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Bingo Card structure
typedef struct BingoCard {
    int numbers[5][5];
    int bingo;
} BingoCard;

// Function to generate a random number
int generateRandomNumber() {
    return rand() % 90 + 1;
}

// Function to mark a number on a Bingo Card
void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card->numbers[i][j] == number) {
                card->numbers[i][j] = -1;
            }
        }
    }
}

// Function to check if a Bingo Card has won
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
    // Create a Bingo Card
    BingoCard card;
    card.bingo = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card.numbers[i][j] = generateRandomNumber();
        }
    }

    // Draw numbers
    for (int i = 0; i < 10; i++) {
        int number = generateRandomNumber();
        markNumber(&card, number);

        // Check if the card has won
        if (hasWon(&card)) {
            card.bingo = 1;
            printf("Bingo!\n");
            break;
        }
    }

    // If the card has not won, print a message
    if (!card.bingo) {
        printf("Sorry, you have not won.\n");
    }

    return 0;
}