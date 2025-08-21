//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

// Function prototypes
void initBoard(int board[BINGO_SIZE][BINGO_SIZE]);
void printBoard(int board[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int board[BINGO_SIZE][BINGO_SIZE], int num);
bool checkBingo(int board[BINGO_SIZE][BINGO_SIZE]);

int main() {
    srand(time(NULL));
    int board[BINGO_SIZE][BINGO_SIZE];
    int calledNumbers[MAX_NUM + 1] = {0}; // Track called numbers
    int num, calls = 0, maxCalls = 75;

    initBoard(board);
    printf("Welcome to Cryptic Bingo Simulator!\n");
    printBoard(board);
    
    while (calls < maxCalls) {
        num = rand() % MAX_NUM + 1; // Random number from 1 to 75
        if (calledNumbers[num] == 0) {
            calledNumbers[num] = 1; // Mark this number as called
            printf("Number called: %d\n", num);
            markNumber(board, num);

            printBoard(board); // Display updated board
            calls++;

            if (checkBingo(board)) {
                printf("Bingo! You have won!\n");
                break;
            }
        }
    }

    if (calls == maxCalls) {
        printf("No more numbers to call! Better luck next time!\n");
    }

    return 0;
}

// Initialize the Bingo board
void initBoard(int board[BINGO_SIZE][BINGO_SIZE]) {
    int colMin[5] = {1, 16, 31, 46, 61}; // Min value for ranges of each column
    int colMax[5] = {15, 30, 45, 60, 75}; // Max value for ranges of each column
    int numCounter = 0;

    for (int col = 0; col < BINGO_SIZE; col++) {
        // Array to track unique numbers in a column
        bool colTracker[MAX_NUM + 1] = {false};
        
        numCounter = 0;
        while (numCounter < BINGO_SIZE) {
            int randNum = rand() % (colMax[col] - colMin[col] + 1) + colMin[col];
            if (!colTracker[randNum]) {
                colTracker[randNum] = true;
                board[numCounter][col] = randNum;
                numCounter++;
            }
        }
    }
    
    board[2][2] = 0; // Free space in the center of the board
}

// Print the Bingo board
void printBoard(int board[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nBingo Board:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == 0) {
                printf(" *  "); // Free space
            } else {
                printf("%2d  ", board[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Mark a number on the board
void markNumber(int board[BINGO_SIZE][BINGO_SIZE], int num) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == num) {
                board[i][j] = 0; // Mark as called
            }
        }
    }
}

// Check for a Bingo
bool checkBingo(int board[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns for Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((board[i][0] == 0 && board[i][1] == 0 && board[i][2] == 0 && 
             board[i][3] == 0 && board[i][4] == 0) || 
            (board[0][i] == 0 && board[1][i] == 0 && board[2][i] == 0 && 
             board[3][i] == 0 && board[4][i] == 0)) {
            return true; // Bingo found
        }
    }

    // Check diagonals
    if ((board[0][0] == 0 && board[1][1] == 0 && board[2][2] == 0 && 
         board[3][3] == 0 && board[4][4] == 0) ||
        (board[0][4] == 0 && board[1][3] == 0 && board[2][2] == 0 && 
         board[3][1] == 0 && board[4][0] == 0)) {
        return true; // Bingo found
    }

    return false; // No Bingo
}