//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 4 // Size of the grid (4x4)
#define TOTAL_PAIRS (SIZE * SIZE) / 2

char board[SIZE][SIZE]; // The board to display
char revealed[SIZE][SIZE]; // Represents revealed cards
char symbols[TOTAL_PAIRS]; // Unique symbols for pairs
int pairsFound = 0; // Number of pairs found by players

void initializeGame() {
    char tempSymbols[TOTAL_PAIRS * 2] = "AABBCCDDEEFFGGHH"; // Total 8 pairs
    srand(time(0));

    // Shuffle symbols
    for (int i = TOTAL_PAIRS * 2 - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char tmp = tempSymbols[i];
        tempSymbols[i] = tempSymbols[j];
        tempSymbols[j] = tmp;
    }

    // Fill the board with shuffled symbols
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = tempSymbols[i * SIZE + j];
            revealed[i][j] = 'X'; // Initialize all cards as hidden
        }
    }
}

void printBoard() {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j] == 'O') {
                printf(" %c ", board[i][j]);
            } else {
                printf(" X ");
            }
        }
        printf("\n");
    }
}

int isMatch(int x1, int y1, int x2, int y2) {
    return board[x1][y1] == board[x2][y2];
}

void playTurn() {
    int x1, y1, x2, y2;

    // First selection
    printf("Select first card (row col): ");
    scanf("%d %d", &x1, &y1);
    revealed[x1][y1] = 'O';
    printBoard();

    // Second selection
    printf("Select second card (row col): ");
    scanf("%d %d", &x2, &y2);
    revealed[x2][y2] = 'O';
    printBoard();

    // Check for a match
    if (isMatch(x1, y1, x2, y2)) {
        printf("It's a match!\n");
        pairsFound++;
    } else {
        printf("Not a match. Try again.\n");
        revealed[x1][y1] = 'X'; // Hide the cards again
        revealed[x2][y2] = 'X'; // Hide the cards again
    }
}

int main() {
    char playAgain;

    printf("Welcome to the Memory Game!\n");
    
    do {
        // Initialize and shuffle the game board
        initializeGame();
        pairsFound = 0;

        while (pairsFound < TOTAL_PAIRS) {
            printBoard();
            playTurn();
        }

        printf("Congratulations! You've found all pairs!\n");
        printf("Do you want to play again? (Y/N): ");
        scanf(" %c", &playAgain);
    } while (playAgain == 'Y' || playAgain == 'y');

    printf("Thank you for playing!\n");
    return 0;
}