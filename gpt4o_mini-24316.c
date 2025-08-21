//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define PAIRS (ROWS * COLS) / 2

void initializeGame(int board[ROWS][COLS]);
void shuffleBoard(int board[ROWS][COLS]);
void displayBoard(int board[ROWS][COLS], int revealed[ROWS][COLS]);
int isGameOver(int revealed[ROWS][COLS]);
void getUserInput(int *row, int *col);
void revealCard(int board[ROWS][COLS], int revealed[ROWS][COLS], int row, int col);
int checkMatch(int board[ROWS][COLS], int row1, int col1, int row2, int col2);
void playMemoryGame();

int main() {
    srand(time(NULL)); // Seed for random number generation
    playMemoryGame();
    return 0;
}

void playMemoryGame() {
    int board[ROWS][COLS] = {0};
    int revealed[ROWS][COLS] = {0};
    
    initializeGame(board);

    while (!isGameOver(revealed)) {
        displayBoard(board, revealed);

        int row1, col1, row2, col2;
        printf("Pick first card (row col): ");
        getUserInput(&row1, &col1);
        revealCard(board, revealed, row1, col1);

        displayBoard(board, revealed);

        printf("Pick second card (row col): ");
        getUserInput(&row2, &col2);
        revealCard(board, revealed, row2, col2);

        if (!checkMatch(board, row1, col1, row2, col2)) {
            printf("No match! Try again.\n");
            revealed[row1][col1] = 0; // Hide the cards again
            revealed[row2][col2] = 0; // Hide the cards again
        } else {
            printf("It's a match!\n");
        }
    }

    printf("Congratulations! You've matched all pairs!\n");
}

void initializeGame(int board[ROWS][COLS]) {
    int values[PAIRS];
    for (int i = 0; i < PAIRS; i++) {
        values[i] = i + 1; // Values from 1 to PAIRS
    }

    // Create the board with pairs
    for (int i = 0; i < PAIRS; i++) {
        board[i / (COLS / 2)][(i % (COLS / 2)) * 2] = values[i];
        board[i / (COLS / 2)][(i % (COLS / 2)) * 2 + 1] = values[i];
    }

    shuffleBoard(board);
}

void shuffleBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS * COLS; i++) {
        int randRow = rand() % ROWS;
        int randCol = rand() % COLS;
        int temp = board[i / COLS][i % COLS];
        board[i / COLS][i % COLS] = board[randRow][randCol];
        board[randRow][randCol] = temp;
    }
}

void displayBoard(int board[ROWS][COLS], int revealed[ROWS][COLS]) {
    printf("\nMemory Game Board:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (revealed[i][j]) {
                printf("%d\t", board[i][j]);
            } else {
                printf("X\t");
            }
        }
        printf("\n");
    }
}

int isGameOver(int revealed[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (!revealed[i][j]) {
                return 0; // Game is not over
            }
        }
    }
    return 1; // Game is over
}

void getUserInput(int *row, int *col) {
    int validInput = 0;
    while (!validInput) {
        scanf("%d %d", row, col);
        if (*row >= 0 && *row < ROWS && *col >= 0 && *col < COLS) {
            validInput = 1;
        } else {
            printf("Invalid input. Please select a valid position (0-3 for both).\n");
        }
    }
}

void revealCard(int board[ROWS][COLS], int revealed[ROWS][COLS], int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        revealed[row][col] = 1; // Reveal the card
    }
}

int checkMatch(int board[ROWS][COLS], int row1, int col1, int row2, int col2) {
    return board[row1][col1] == board[row2][col2];
}