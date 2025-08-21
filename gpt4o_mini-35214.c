//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Function to initialize the bingo board
void initializeBoard(int board[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[MAX_NUMBER] = {0};
    int count = 0;
    
    // Fill the bingo board
    for (int col = 0; col < BINGO_SIZE; col++) {
        int rangeStart = col * 15 + 1;
        int rangeEnd = rangeStart + 14; // Each column has 15 numbers
        
        for (int i = 0; i < BINGO_SIZE; i++) {
            int num;
            do {
                num = (rand() % (rangeEnd - rangeStart + 1)) + rangeStart;
            } while (numbers[num - 1]); // Ensure no duplicates
            
            board[i][col] = num;
            numbers[num - 1] = 1; // Mark this number as used
        }
    }
    
    // Set the center of the board to free space
    board[2][2] = 0;
}

// Function to print the bingo board
void printBoard(int board[BINGO_SIZE][BINGO_SIZE]) {
    printf("B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%-3d ", board[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to check if a player has won
int checkWin(int board[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        int rowCount = 0;
        int colCount = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == 0) rowCount++;
            if (board[j][i] == 0) colCount++;
        }
        if (rowCount == BINGO_SIZE || colCount == BINGO_SIZE) return 1;
    }

    // Check diagonals
    int diag1Count = 0, diag2Count = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (board[i][i] == 0) diag1Count++;
        if (board[i][BINGO_SIZE - 1 - i] == 0) diag2Count++;
    }
    if (diag1Count == BINGO_SIZE || diag2Count == BINGO_SIZE) return 1;

    return 0; // No win found
}

// Function to mark a number on the board
void markNumber(int board[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == number) {
                board[i][j] = 0; // Marking the number as "drawn"
            }
        }
    }
}

// Main function for game simulation
int main() {
    srand(time(NULL)); // Seed for random number generation

    int board[BINGO_SIZE][BINGO_SIZE];
    int drawHistory[MAX_NUMBER] = {0};
    int drawCount = 0;

    // Initialize the bingo board
    initializeBoard(board);
    
    // Print the initial board
    printf("Your Bingo Board:\n");
    printBoard(board);
    
    // Game loop
    while (1) {
        if (drawCount >= MAX_NUMBER - 1) {
            printf("All numbers have been drawn, game over!\n");
            break;
        }

        int number;
        do {
            number = (rand() % MAX_NUMBER) + 1; // Generate a random number between 1 and 75
        } while (drawHistory[number - 1]); // Ensure no duplicates in drawn numbers

        drawHistory[number - 1] = 1; // Mark this number as drawn
        drawCount++;

        printf("\nDrawn number: %d\n", number);
        markNumber(board, number);
        printBoard(board);

        // Check for win
        if (checkWin(board)) {
            printf("Bingo! You've won!\n");
            break;
        }

        // Wait for user input to continue
        printf("Press Enter to draw the next number...");
        getchar();
    }

    return 0;
}