//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MAX_NUMBER 75

// Function declarations
void initializeBingoCard(int card[SIZE][SIZE]);
void printBingoCard(int card[SIZE][SIZE]);
void generateBingoNumbers(int numbers[MAX_NUMBER]);
int checkForBingo(int card[SIZE][SIZE]);
void markNumber(int card[SIZE][SIZE], int number);

// Main function
int main() {
    int bingoCard[SIZE][SIZE];
    int calledNumbers[MAX_NUMBER] = {0};
    int number, isBingo = 0;

    srand(time(NULL));

    initializeBingoCard(bingoCard);
    printf("Your Bingo Card:\n");
    printBingoCard(bingoCard);

    generateBingoNumbers(calledNumbers);
    
    while (!isBingo) {
        number = rand() % MAX_NUMBER + 1;
        printf("Number called: %d\n", number);
        markNumber(bingoCard, number);
        printBingoCard(bingoCard);
        
        isBingo = checkForBingo(bingoCard);
        if (isBingo) {
            printf("Bingo! You've won!\n");
        }
        
        // Simulating a pause to observe the output
        printf("Press Enter to continue...\n");
        getchar();
    }
    
    return 0;
}

// Function to initialize the Bingo card
void initializeBingoCard(int card[SIZE][SIZE]) {
    int num, i, j;
    int colNum;

    for (colNum = 0; colNum < SIZE; colNum++) {
        for (i = 0; i < SIZE; i++) {
            do {
                num = rand() % MAX_NUMBER + 1;
            } while (i != 0 && num == card[i - 1][colNum]); // Prevent duplicates

            card[i][colNum] = num; // Fill column
        }
    }
    
    // Set the center space to 0 (free space)
    card[SIZE / 2][SIZE / 2] = 0;
}

// Function to print the Bingo card
void printBingoCard(int card[SIZE][SIZE]) {
    printf(" B   I   N   G   O\n");
    printf("-------------------\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  "); // Free space
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Function to generate Bingo numbers
void generateBingoNumbers(int numbers[MAX_NUMBER]) {
    for (int i = 0; i < MAX_NUMBER; i++) {
        numbers[i] = i + 1; // Initialize bingo numbers 1 to 75
    }
}

// Function to check for Bingo
int checkForBingo(int card[SIZE][SIZE]) {
    // Check Rows
    for (int i = 0; i < SIZE; i++) {
        int rowBingo = 1;
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] != 0) {
                rowBingo = 0;
                break;
            }
        }
        if (rowBingo) return 1; // Bingo found in row
    }

    // Check Columns
    for (int j = 0; j < SIZE; j++) {
        int colBingo = 1;
        for (int i = 0; i < SIZE; i++) {
            if (card[i][j] != 0) {
                colBingo = 0;
                break;
            }
        }
        if (colBingo) return 1; // Bingo found in column
    }

    // Check Diagonals
    int diag1Bingo = 1, diag2Bingo = 1;
    for (int i = 0; i < SIZE; i++) {
        if (card[i][i] != 0) diag1Bingo = 0; // Primary diagonal
        if (card[i][SIZE - i - 1] != 0) diag2Bingo = 0; // Secondary diagonal
    }
    
    return diag1Bingo || diag2Bingo; // Return if any bingo found
}

// Function to mark called numbers on the Bingo card
void markNumber(int card[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark with 0 if number is found
            }
        }
    }
}