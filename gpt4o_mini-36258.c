//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5

// Structure to hold the Bingo board
typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
} BingoBoard;

// Function prototypes
void initializeBoard(BingoBoard *board);
void printBoard(const BingoBoard *board);
void markNumber(BingoBoard *board, int number);
bool checkBingo(const BingoBoard *board);

int main() {
    srand(time(NULL));
    BingoBoard board;
    int number;
    bool gameActive = true;
    
    printf("Welcome to the Bingo Simulator!\n");
    
    // Initialize the Bingo board
    initializeBoard(&board);
    
    // Main game loop
    while (gameActive) {
        printf("\nCurrent Bingo Board:\n");
        printBoard(&board);
        
        // Generate a random number between 1 and 75
        number = rand() % 75 + 1;
        printf("Generated number: %d\n", number);
        
        // Mark the number if it exists on the board
        markNumber(&board, number);
        
        // Check for Bingo
        if (checkBingo(&board)) {
            printf("BINGO! You've won!\n");
            gameActive = false;
        } else {
            // Option to continue playing
            char continueChoice;
            printf("Do you want to continue playing? (y/n): ");
            scanf(" %c", &continueChoice);
            if (continueChoice != 'y') {
                gameActive = false;
            }
        }
    }
    
    printf("Thanks for playing!\n");
    return 0;
}

// Initialize the Bingo board with random numbers
void initializeBoard(BingoBoard *board) {
    bool used[76] = {false}; // To keep track of used numbers

    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            int num;
            do {
                num = rand() % 75 + 1; // Get a number between 1 and 75
            } while (used[num]); // Keep generating until we find an unused number
            used[num] = true; // Mark this number as used
            board->numbers[i][j] = num; // Assign it to the board
            board->marked[i][j] = false; // Initially mark as not marked
        }
    }

    // Set the center of the board to free space (standard Bingo rule)
    board->marked[2][2] = true;
}

// Print the Bingo board to the console
void printBoard(const BingoBoard *board) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board->marked[i][j]) {
                printf("[ X ] "); // Marked number
            } else {
                printf("[ %2d ] ", board->numbers[i][j]); // Unmarked number
            }
        }
        printf("\n");
    }
}

// Mark the number on the Bingo board if it exists
void markNumber(BingoBoard *board, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board->numbers[i][j] == number) {
                board->marked[i][j] = true; // Mark the number
                printf("Marked: %d at position (%d, %d)\n", number, i + 1, j + 1);
            }
        }
    }
}

// Check if there is Bingo (complete line or column)
bool checkBingo(const BingoBoard *board) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        int rowCount = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board->marked[i][j]) {
                rowCount++;
            }
        }
        if (rowCount == BINGO_SIZE) {
            return true; // Bingo found in row
        }
    }
    
    // Check columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        int colCount = 0;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (board->marked[i][j]) {
                colCount++;
            }
        }
        if (colCount == BINGO_SIZE) {
            return true; // Bingo found in column
        }
    }

    // Check diagonals
    int diag1Count = 0, diag2Count = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (board->marked[i][i]) diag1Count++;
        if (board->marked[i][BINGO_SIZE - i - 1]) diag2Count++;
    }
    if (diag1Count == BINGO_SIZE || diag2Count == BINGO_SIZE) {
        return true; // Bingo found in diagonals
    }

    return false; // No Bingo found
}