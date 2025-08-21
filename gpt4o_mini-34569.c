//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

// Function prototypes
void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]);
void drawNumber(int *drawnNumbers, int *count);
bool checkForBingo(int card[BINGO_SIZE][BINGO_SIZE]);

int main() {
    srand(time(0)); // Seed for random number generation
    int bingoCard[BINGO_SIZE][BINGO_SIZE] = {0};
    int drawnNumbers[MAX_NUM] = {0};
    int drawCount = 0;

    printf("Welcome to the Bingo Simulator!\n");

    // Generate Bingo card
    generateBingoCard(bingoCard);
    printBingoCard(bingoCard);

    while (drawCount < MAX_NUM) {
        drawNumber(drawnNumbers, &drawCount);
        printf("\nDrawn Number: %d\n", drawnNumbers[drawCount - 1]);
        printBingoCard(bingoCard);
        
        // Check for Bingo after every draw
        if (checkForBingo(bingoCard)) {
            printf("Bingo! You won!\n");
            break;
        }

        printf("Press Enter to continue drawing.\n");
        getchar(); // Waiting for user to proceed
    }

    if (drawCount == MAX_NUM) {
        printf("No more numbers to draw. Better luck next time!\n");
    }
    
    return 0;
}

// Function to generate a Bingo card
void generateBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int num;
    // Define ranges for Bingo columns
    int ranges[5][2] = { {1, 15}, {16, 30}, {31, 45}, {46, 60}, {61, 75} };

    // Generate unique numbers for the card
    for (int col = 0; col < BINGO_SIZE; col++) {
        int nums[BINGO_SIZE] = {0};
        for (int row = 0; row < BINGO_SIZE; row++) {
            while (1) {
                num = rand() % (ranges[col][1] - ranges[col][0] + 1) + ranges[col][0];
                bool unique = true;

                for (int i = 0; i < row; i++) {
                    if (nums[i] == num) {
                        unique = false;
                        break;
                    }
                }
                if (unique) {
                    nums[row] = num;
                    card[row][col] = num;
                    break;
                }
            }
        }
    }
    
    // Set the center space as free
    card[2][2] = 0; // Free space
}

// Function to print the Bingo card
void printBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nYour Bingo Card:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  "); // Free space marker
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to draw a Bingo number
void drawNumber(int *drawnNumbers, int *count) {
    int num;
    while (1) {
        num = rand() % MAX_NUM + 1; // Draw a number between 1 and 75
        if (!drawnNumbers[num - 1]) { // Check if the number has already been drawn
            drawnNumbers[num - 1] = num; // Mark as drawn
            (*count)++;
            break;
        }
    }
}

// Function to check for Bingo
bool checkForBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns for Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool rowBingo = true, colBingo = true;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] != 0) rowBingo = false; // Not all numbers marked
            if (card[j][i] != 0) colBingo = false; // Not all numbers marked
        }
        if (rowBingo || colBingo) return true;
    }

    // Check diagonals for Bingo
    bool diag1Bingo = true, diag2Bingo = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) diag1Bingo = false; // First diagonal
        if (card[i][BINGO_SIZE - i - 1] != 0) diag2Bingo = false; // Second diagonal
    }
    
    return (diag1Bingo || diag2Bingo);
}