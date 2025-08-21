//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: real-life
/*
 * Bingo Simulator
 *
 * This program simulates a game of Bingo.
 * It generates a random number and checks if it matches any of the numbers in the player's card.
 * If a match is found, the player wins.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 100
#define NUM_BALL_PER_CARD 25
#define BINGO_THRESHOLD 5

// Function prototypes
void generateBingoNumbers();
void printBingoCard();
int checkBingo(int num);

// Global variables
int bingoNumbers[NUM_CARDS][NUM_BALL_PER_CARD];
int bingoCard[NUM_BALL_PER_CARD];
int bingoCount;

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the Bingo numbers
    generateBingoNumbers();

    // Print the Bingo card
    printBingoCard();

    // Loop until a player wins
    while (bingoCount < BINGO_THRESHOLD) {
        // Get a random number
        int num = rand() % 100;

        // Check if the number is on the card
        if (checkBingo(num)) {
            // Increment the bingo count
            bingoCount++;

            // Print the winner
            printf("Player %d wins!\n", bingoCount);
        }
    }

    return 0;
}

// Function to generate the Bingo numbers
void generateBingoNumbers() {
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < NUM_BALL_PER_CARD; j++) {
            bingoNumbers[i][j] = rand() % 100;
        }
    }
}

// Function to print the Bingo card
void printBingoCard() {
    for (int i = 0; i < NUM_BALL_PER_CARD; i++) {
        printf("%d ", bingoCard[i]);
    }
    printf("\n");
}

// Function to check if the number is on the card
int checkBingo(int num) {
    for (int i = 0; i < NUM_BALL_PER_CARD; i++) {
        if (bingoCard[i] == num) {
            return 1;
        }
    }
    return 0;
}