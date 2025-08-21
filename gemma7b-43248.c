//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Bingo Card
typedef struct BingoCard {
    int numbers[5][5];
    int freeSpace;
    int wins;
} BingoCard;

// Function to generate a random number between two numbers
int randNum(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to mark a number on the bingo card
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

    // Check free space
    if (card->freeSpace == -1) {
        return 1;
    }

    return 0;
}

int main() {
    // Create a bingo card
    BingoCard card;
    card.freeSpace = 0;
    card.wins = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card.numbers[i][j] = randNum(1, 50);
        }
    }

    // Generate numbers
    int num;
    while (!hasWon(&card)) {
        num = randNum(1, 50);
        markNumber(&card, num);
    }

    // Print the winning card
    printf("Congratulations! You have won!\n");
    printf("Your bingo card is:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card.numbers[i][j]);
        }
        printf("\n");
    }

    // Increment the number of wins
    card.wins++;

    return 0;
}