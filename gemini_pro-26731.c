//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>
#include <math.h>

// Number of elements in the game card
#define CARD_SIZE 5

// Initialize the game card with random numbers
void initCard(int card[CARD_SIZE][CARD_SIZE]) {
    // Seed the random number generator with the time
    srand(time(NULL));

    // Fill the card with random numbers between 1 and 99
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card[i][j] = rand() % 100 + 1;
        }
    }
}

// Print the game card
void printCard(int card[CARD_SIZE][CARD_SIZE]) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            printf("%d  ", card[i][j]);
        }
        printf("\n");
    }
}

// Check if the number is on the card
bool checkNumber(int card[CARD_SIZE][CARD_SIZE], int number) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card[i][j] == number) {
                return true;
            }
        }
    }
    return false;
}

// Mark the number on the card
void markNumber(int card[CARD_SIZE][CARD_SIZE], int number) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = -1;
            }
        }
    }
}

// Check if the card has a winning pattern
bool checkBingo(int card[CARD_SIZE][CARD_SIZE]) {
    // Check for horizontal lines
    for (int i = 0; i < CARD_SIZE; i++) {
        bool bingo = true;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card[i][j] != -1) {
                bingo = false;
                break;
            }
        }
        if (bingo) {
            return true;
        }
    }

    // Check for vertical lines
    for (int j = 0; j < CARD_SIZE; j++) {
        bool bingo = true;
        for (int i = 0; i < CARD_SIZE; i++) {
            if (card[i][j] != -1) {
                bingo = false;
                break;
            }
        }
        if (bingo) {
            return true;
        }
    }

    // Check for diagonal lines
    bool bingo = true;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card[i][i] != -1) {
            bingo = false;
            break;
        }
    }
    if (bingo) {
        return true;
    }

    bingo = true;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card[i][CARD_SIZE - i - 1] != -1) {
            bingo = false;
            break;
        }
    }
    if (bingo) {
        return true;
    }

    return false;
}

// Play the game
void playBingo() {
    // Initialize the game card
    int card[CARD_SIZE][CARD_SIZE];
    initCard(card);

    // Print the game card
    printf("Your game card:\n");
    printCard(card);

    // Generate random numbers until someone wins
    int number;
    while (!checkBingo(card)) {
        // Generate a random number
        number = rand() % 100 + 1;

        // Check if the number is on the card
        if (checkNumber(card, number)) {
            // Mark the number on the card
            markNumber(card, number);

            // Print the updated game card
            printf("\nUpdated game card:\n");
            printCard(card);
        }
    }

    // Someone won! Print the winning card
    printf("\nBINGO! Winning card:\n");
    printCard(card);
}

// Main function
int main() {
    // Play the game
    playBingo();

    return 0;
}