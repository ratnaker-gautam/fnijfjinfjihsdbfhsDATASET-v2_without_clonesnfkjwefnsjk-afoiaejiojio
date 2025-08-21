//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5  // Size of the Bingo card

// Function to initialize the Bingo card
void initializeBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int nums[75];
    for (int i = 0; i < 75; i++) {
        nums[i] = i + 1;
    }
    
    // Shuffle the numbers
    for (int i = 0; i < 75; i++) {
        int r = rand() % 75;
        int temp = nums[i];
        nums[i] = nums[r];
        nums[r] = temp;
    }
    
    // Fill the Bingo card
    int index = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (i == 2 && j == 2) {
                card[i][j] = 0;  // Free space in the center
            } else {
                card[i][j] = nums[index++];
            }
        }
    }
}

// Function to display the Bingo card
void displayBingoCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("B  I  N  G  O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" * ");
            } else {
                printf("%2d ", card[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to mark a number on the Bingo card
bool markNumber(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0;  // Mark the number as 0
                return true;
            }
        }
    }
    return false;
}

// Function to check for Bingo
bool checkBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 &&
             card[i][3] == 0 && card[i][4] == 0) || 
            (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 &&
             card[3][i] == 0 && card[4][i] == 0)) {
            return true;
        }
    }
    // Check diagonals
    if ((card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 &&
         card[3][3] == 0 && card[4][4] == 0) ||
        (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 &&
         card[3][1] == 0 && card[4][0] == 0)) {
        return true;
    }
    return false;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    initializeBingoCard(bingoCard);
    displayBingoCard(bingoCard);

    int drawnNumbers[75]; // To keep track of drawn numbers
    for (int i = 0; i < 75; i++) {
        drawnNumbers[i] = i + 1;
    }

    // Shuffle drawn numbers
    for (int i = 0; i < 75; i++) {
        int r = rand() % 75;
        int temp = drawnNumbers[i];
        drawnNumbers[i] = drawnNumbers[r];
        drawnNumbers[r] = temp;
    }

    printf("\nStarting the Bingo game!\n");

    for (int i = 0; i < 75; i++) {
        int numberDrawn = drawnNumbers[i];
        printf("Number drawn: %d\n", numberDrawn);
        
        if (markNumber(bingoCard, numberDrawn)) {
            printf("Marked Number: %d\n", numberDrawn);
        } else {
            printf("Number %d not found on card.\n", numberDrawn);
        }

        displayBingoCard(bingoCard);

        if (checkBingo(bingoCard)) {
            printf("Bingo! You have won!\n");
            break;
        }

        printf("Press Enter to draw next number...");
        getchar(); // Wait for user input
    }

    if (!checkBingo(bingoCard)) {
        printf("No Bingo after all numbers were drawn.\n");
    }

    return 0;
}