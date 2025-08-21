//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 4
#define TOTAL_PAIRS (SIZE * SIZE) / 2

// Function prototypes
void initializeBoard(char board[SIZE][SIZE]);
void shuffleBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE], int revealed[SIZE][SIZE]);
int selectCard(int *row, int *col, int revealed[SIZE][SIZE]);
int checkMatch(char board[SIZE][SIZE], int row1, int col1, int row2, int col2);
int isGameWon(int revealed[SIZE][SIZE]);
void clearScreen();

int main() {
    char board[SIZE][SIZE];
    int revealed[SIZE][SIZE] = {0}; // 0: hidden, 1: revealed
    int totalRevealed = 0;
    int row1, col1, row2, col2;

    printf("Starting Memory Game...\n");
    initializeBoard(board);
    shuffleBoard(board);

    while (totalRevealed < TOTAL_PAIRS) {
        clearScreen();
        printBoard(board, revealed);

        // Select the first card
        printf("Select the first card:\n");
        selectCard(&row1, &col1, revealed);
        revealed[row1][col1] = 1;
        clearScreen();
        printBoard(board, revealed);

        // Select the second card
        printf("Select the second card:\n");
        selectCard(&row2, &col2, revealed);
        revealed[row2][col2] = 1;
        clearScreen();
        printBoard(board, revealed);

        // Check for match
        if (checkMatch(board, row1, col1, row2, col2)) {
            printf("It's a match!\n");
            totalRevealed += 2;
        } else {
            printf("No match! Press Enter to continue...\n");
            revealed[row1][col1] = revealed[row2][col2] = 0;
            getchar();
        }
    }

    printf("Congratulations, you've revealed all pairs!\n");
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    char symbols[TOTAL_PAIRS * 2];
    int index = 0;

    // Fill symbols with pairs of letters
    for (char ch = 'A'; ch < 'A' + TOTAL_PAIRS; ch++) {
        symbols[index++] = ch;
        symbols[index++] = ch;
    }

    // Initialize the board with empty spaces
    memset(board, ' ', sizeof(char) * SIZE * SIZE);
}

void shuffleBoard(char board[SIZE][SIZE]) {
    char symbols[TOTAL_PAIRS * 2];
    int index = 0;

    // Fill symbols with pairs of letters
    for (char ch = 'A'; ch < 'A' + TOTAL_PAIRS; ch++) {
        symbols[index++] = ch;
        symbols[index++] = ch;
    }

    // Shuffle the symbols
    srand(time(NULL));
    for (int i = TOTAL_PAIRS * 2 - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = symbols[i];
        symbols[i] = symbols[j];
        symbols[j] = temp;
    }

    // Place shuffled symbols on the board
    index = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = symbols[index++];
        }
    }
}

void printBoard(char board[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    printf("Memory Game Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf("[%c] ", board[i][j]);
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
}

int selectCard(int *row, int *col, int revealed[SIZE][SIZE]) {
    int valid = 0;
    while (!valid) {
        printf("Enter row and column (0-3 0-3): ");
        scanf("%d %d", row, col);
        if (*row >= 0 && *row < SIZE && *col >= 0 && *col < SIZE && !revealed[*row][*col]) {
            valid = 1;
        } else {
            printf("Invalid selection. Try again.\n");
        }
    }
    return 0;
}

int checkMatch(char board[SIZE][SIZE], int row1, int col1, int row2, int col2) {
    return board[row1][col1] == board[row2][col2];
}

int isGameWon(int revealed[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j] == 0) {
                return 0; // Game not yet won
            }
        }
    }
    return 1; // Game won
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code for clearing the screen
}