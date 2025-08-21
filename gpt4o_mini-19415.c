//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define NUM_COUNT 75

// Function declarations
void initializeBoard(int board[SIZE][SIZE]);
void printBoard(int board[SIZE][SIZE]);
void drawNumber(int drawnNumbers[NUM_COUNT], int *drawCount);
int checkWin(int board[SIZE][SIZE]);
void markNumber(int board[SIZE][SIZE], int number);
int isAllMarked(int line[SIZE]);

int main() {
    int playerBoard[SIZE][SIZE];
    int drawnNumbers[NUM_COUNT] = {0};
    int drawCount = 0;
    
    srand(time(NULL));
    initializeBoard(playerBoard);
    
    printf("Your Bingo Board:\n");
    printBoard(playerBoard);
    
    while (1) {
        drawNumber(drawnNumbers, &drawCount);
        printf("Drawn Number: %d\n", drawnNumbers[drawCount - 1]);
        
        markNumber(playerBoard, drawnNumbers[drawCount - 1]);
        printBoard(playerBoard);
        
        if (checkWin(playerBoard)) {
            printf("Bingo! You've won!\n");
            break;
        }

        printf("Press Enter to draw the next number...\n");
        while (getchar() != '\n');
    }

    return 0;
}

// Initialize player's Bingo board with random numbers
void initializeBoard(int board[SIZE][SIZE]) {
    int num;
    int filled[NUM_COUNT] = {0}; // tracking filled numbers

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            do {
                num = rand() % NUM_COUNT + 1; // Random number between 1 and 75
            } while (filled[num - 1] != 0); // Ensure unique numbers
            
            filled[num - 1] = 1; // Mark this number as filled
            board[i][j] = num;    // Assign number to the board
        }
    }
}

// Print the Bingo board
void printBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == -1) // Marked numbers
                printf(" *  ");
            else
                printf("%2d  ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Draw a number and store it
void drawNumber(int drawnNumbers[NUM_COUNT], int *drawCount) {
    int num;
    do {
        num = rand() % NUM_COUNT + 1; // Random number between 1 and 75
    } while (drawnNumbers[num - 1] != 0); // Ensure unique drawn numbers
    
    drawnNumbers[num - 1] = 1; // Mark this number as drawn
    (*drawCount)++;
    drawnNumbers[(*drawCount) - 1] = num; // Store the drawn number in sequence
}

// Check if the player has won
int checkWin(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (isAllMarked(board[i])) // Check rows
            return 1;
        
        int col[SIZE];
        for (int j = 0; j < SIZE; j++)
            col[j] = board[j][i]; // Prepare column for checking
        
        if (isAllMarked(col)) // Check columns
            return 1;
    }
    // Check diagonals
    int diag1[SIZE], diag2[SIZE];
    for (int i = 0; i < SIZE; i++) {
        diag1[i] = board[i][i];             // From top-left to bottom-right
        diag2[i] = board[i][SIZE - i - 1]; // From top-right to bottom-left
    }
    if (isAllMarked(diag1) || isAllMarked(diag2)) // Check both diagonals
        return 1;

    return 0; // Not a win yet
}

// Mark the number on the Bingo board
void markNumber(int board[SIZE][SIZE], int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == number)
                board[i][j] = -1; // Marked
        }
    }
}

// Check if all numbers in a line are marked
int isAllMarked(int line[SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (line[i] != -1)
            return 0; // Found an unmarked number
    }
    return 1; // All numbers are marked
}