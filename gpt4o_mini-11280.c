//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5

// Function prototypes
void generateCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE]);
bool markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number);
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]);
void drawNumber(int *number);
void playBingo();

// Main function
int main() {
    printf("Welcome to the Bingo Simulator!\n");
    playBingo();
    return 0;
}

// Function to generate a Bingo card with random numbers
void generateCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int columnStarts[5] = {1, 16, 31, 46, 61};
    int numbersUsed[75] = {0}; // Track used numbers to avoid duplicates

    for (int col = 0; col < BINGO_SIZE; col++) {
        int start = columnStarts[col];
        int end = start + 15;

        for (int row = 0; row < BINGO_SIZE; row++) {
            int number;
            do {
                number = rand() % (end - start) + start;
            } while (numbersUsed[number - 1] == 1); // Avoid duplicates

            numbersUsed[number - 1] = 1; // Mark this number as used
            card[row][col] = number;
        }
        // Center space for Free Space in the Bingo card at position (2, 2)
        if (col == 2) {
            card[2][2] = 0; // 0 will indicate a free space
        }
    }
}

// Function to print the Bingo card
void printCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nB   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *   "); // Print an asterisk for Free Space
            } else {
                printf("%-4d ", card[row][col]);
            }
        }
        printf("\n");
    }
}

// Function to mark a number on the Bingo card
bool markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = -1; // Mark the number as called
                return true;
            }
        }
    }
    return false; // Number not found
}

// Function to check for Bingo
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] == -1 && card[i][1] == -1 && card[i][2] == -1 && card[i][3] == -1 && card[i][4] == -1) ||
            (card[0][i] == -1 && card[1][i] == -1 && card[2][i] == -1 && card[3][i] == -1 && card[4][i] == -1)) {
            return true; // Bingo found in row or column
        }
    }

    // Check diagonals
    if ((card[0][0] == -1 && card[1][1] == -1 && card[2][2] == -1 && card[3][3] == -1 && card[4][4] == -1) ||
        (card[0][4] == -1 && card[1][3] == -1 && card[2][2] == -1 && card[3][1] == -1 && card[4][0] == -1)) {
        return true; // Bingo found in diagonal
    }

    return false; // No Bingo
}

// Function to draw a number
void drawNumber(int *number) {
    *number = rand() % 75 + 1; // Generate random number between 1 and 75
}

// Function to play Bingo
void playBingo() {
    srand(time(NULL)); // Seed the random number generator
    int card[BINGO_SIZE][BINGO_SIZE];
    generateCard(card);

    printCard(card);

    int drawnNumber;
    while (true) {
        drawNumber(&drawnNumber);
        printf("\nDrawn Number: %d\n", drawnNumber);
        
        if (markNumber(card, drawnNumber)) {
            printf("Number %d has been marked!\n", drawnNumber);
        } else {
            printf("Number %d not found on your card.\n", drawnNumber);
        }

        printCard(card);

        if (checkBingo(card)) {
            printf("Bingo! You've won!\n");
            break;
        }
        
        printf("Press Enter to draw the next number...");
        getchar(); // Wait for user to press Enter
    }
}