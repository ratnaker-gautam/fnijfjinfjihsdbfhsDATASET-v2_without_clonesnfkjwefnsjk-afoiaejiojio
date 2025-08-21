//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Function to initialize the Bingo card
void initializeBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[MAX_NUMBER] = {0};
    int num, count = 0;
    
    // Fill card with unique random numbers
    for (int j = 0; j < BINGO_SIZE; j++) {
        int col = j * 15; // Columns: B:1-15, I:16-30, N:31-45, G:46-60, O:61-75
        for (int i = 0; i < BINGO_SIZE; i++) {
            do {
                num = (rand() % 15) + col + 1;
            } while (numbers[num - 1] != 0); // Check if number is already used
            
            numbers[num - 1] = 1; // Mark number as used
            card[i][j] = num; // Add to card
        }
    }
    
    // Set the center space to 0 (free space)
    card[2][2] = 0;
}

// Function to print the Bingo card
void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  "); // Free space in center
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to draw a random number
int drawNumber(int drawnNumbers[MAX_NUMBER]) {
    int num;
    do {
        num = (rand() % MAX_NUMBER) + 1;
    } while (drawnNumbers[num - 1]);
    drawnNumbers[num - 1] = 1; // Mark number as drawn
    return num;
}

// Function to mark the card and check for Bingo
int markCard(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = -1; // Mark the number as called (-1)
                return 1; // Marked successfully
            }
        }
    }
    return 0; // Number not found
}

// Function to check for Bingo
int checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    int row, col;

    // Check rows and columns for Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        row = 1; col = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] != -1) row = 0; // Row check
            if (card[j][i] != -1) col = 0; // Column check
        }
        if (row || col) return 1; // Bingo found
    }

    // Check diagonals for Bingo
    row = 1; col = 1;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != -1) row = 0; // Diagonal 1
        if (card[i][BINGO_SIZE - 1 - i] != -1) col = 0; // Diagonal 2
    }
    if (row || col) return 1;

    return 0; // No Bingo
}

// Main function to run the Bingo game
int main() {
    int card[BINGO_SIZE][BINGO_SIZE];
    int drawnNumbers[MAX_NUMBER] = {0};
    int number, bingo = 0;

    srand(time(NULL)); // Seed for random number generator
    initializeBingoCard(card); // Create Bingo card
    printBingoCard(card); // Display the card

    // Game loop for drawing numbers
    while (!bingo) {
        printf("Drawing a number...\n");
        number = drawNumber(drawnNumbers);
        printf("Number drawn: %d\n", number);

        if (markCard(card, number)) {
            printf("You've got it!\n");
        } else {
            printf("Number %d does not exist on your card.\n", number);
        }

        printBingoCard(card); // Show current state of the card

        bingo = checkBingo(card);
    }

    printf("BINGO! You've won!\n");
    return 0; // End of program
}