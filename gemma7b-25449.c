//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Bingo Card structure
typedef struct BingoCard {
    int numbers[5][5];
    int freeSpaces;
    int wins;
} BingoCard;

// Function to generate a random number between 1 and 99
int generateRandomNumber() {
    return rand() % 99 + 1;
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
int checkWin(BingoCard *card) {
    // Check rows
    for (int i = 0; i < 5; i++) {
        if (card->numbers[i][0] == card->numbers[i][1] &&
            card->numbers[i][0] == card->numbers[i][2] &&
            card->numbers[i][0] == card->numbers[i][3] &&
            card->numbers[i][0] == card->numbers[i][4] &&
            card->numbers[i][0] != -1) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < 5; j++) {
        if (card->numbers[0][j] == card->numbers[1][j] &&
            card->numbers[0][j] == card->numbers[2][j] &&
            card->numbers[0][j] == card->numbers[3][j] &&
            card->numbers[0][j] == card->numbers[4][j] &&
            card->numbers[0][j] != -1) {
            return 1;
        }
    }

    // Check diagonals
    if (card->numbers[0][0] == card->numbers[1][1] &&
        card->numbers[0][0] == card->numbers[2][2] &&
        card->numbers[0][0] == card->numbers[3][3] &&
        card->numbers[0][0] == card->numbers[4][4] &&
        card->numbers[0][0] != -1) {
        return 1;
    }

    // No win
    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo card
    BingoCard card;
    card.freeSpaces = 16;
    card.wins = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card.numbers[i][j] = generateRandomNumber();
        }
    }

    // Draw numbers
    for (int i = 0; i < 10; i++) {
        int number = generateRandomNumber();
        markNumber(&card, number);
    }

    // Check if the card has won
    if (checkWin(&card)) {
        printf("You have won!\n");
        card.wins++;
    } else {
        printf("Sorry, you have not won.\n");
    }

    // Print the card
    printf("Your bingo card:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card.numbers[i][j]);
        }
        printf("\n");
    }

    // Print the number of wins
    printf("Number of wins: %d\n", card.wins);

    return 0;
}