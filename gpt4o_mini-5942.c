//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define CARD_SIZE 5
#define MAX_NUM 75
#define BINGO "BINGO!"

// Function to initialize Bingo card with random numbers
void initializeCard(int card[CARD_SIZE][CARD_SIZE]) {
    // Array to keep track of drawn numbers to avoid duplicates
    int drawnNumbers[MAX_NUM + 1] = {0};

    // Generate numbers for each column of the Bingo card
    for (int col = 0; col < CARD_SIZE; col++) {
        int minNumber, maxNumber;

        // Set min and max based on column
        minNumber = col * 15 + 1;
        maxNumber = (col + 1) * 15;

        // Fill the column with unique random numbers
        for (int row = 0; row < CARD_SIZE; row++) {
            int num;
            do {
                num = (rand() % (maxNumber - minNumber + 1)) + minNumber;
            } while (drawnNumbers[num]); // Check for uniqueness

            drawnNumbers[num] = 1; // Mark number as drawn
            card[row][col] = num;   // Assign number to card
        }
    }

    card[2][2] = 0; // Free space in the center
}

// Function to print the Bingo card
void printCard(int card[CARD_SIZE][CARD_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < CARD_SIZE; row++) {
        for (int col = 0; col < CARD_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  "); // Free space
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
}

// Function to check if the current card has a Bingo
int checkBingo(int card[CARD_SIZE][CARD_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < CARD_SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && card[i][3] == 0 && card[i][4] == 0) ||
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && card[3][i] == 0 && card[4][i] == 0)) {
            return 1; // Bingo found
        }
    }

    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && card[3][1] == 0 && card[4][0] == 0)) {
        return 1; // Bingo found
    }

    return 0; // No Bingo
}

// Function to draw a random number
int drawNumber(int drawnNumbers[MAX_NUM + 1]) {
    int num;
    do {
        num = rand() % MAX_NUM + 1;
    } while (drawnNumbers[num]); // Ensure we don't draw the same number
    drawnNumbers[num] = 1; // Mark number as drawn
    return num;
}

// Main function to simulate the Bingo game
int main() {
    srand(time(NULL)); // Seed random number generator
    int card[CARD_SIZE][CARD_SIZE];
    int drawnNumbers[MAX_NUM + 1] = {0}; // Initialize drawn numbers

    // Initialize and print the Bingo card
    initializeCard(card);
    printCard(card);

    printf("\nWelcome to the Bingo Game!\n");

    while (1) {
        printf("Press enter to draw a number...");
        getchar(); // Wait for user input to draw

        int drawn = drawNumber(drawnNumbers);
        printf("Drawn number: %d\n", drawn);

        // Mark the drawn number on the card if present
        for (int row = 0; row < CARD_SIZE; row++) {
            for (int col = 0; col < CARD_SIZE; col++) {
                if (card[row][col] == drawn) {
                    card[row][col] = 0; // Mark as drawn (or free)
                }
            }
        }

        printCard(card); // Print updated card

        // Check for Bingo
        if (checkBingo(card)) {
            printf("%s! You Win!\n", BINGO);
            break; // Exit the game loop
        }
    }

    return 0;
}