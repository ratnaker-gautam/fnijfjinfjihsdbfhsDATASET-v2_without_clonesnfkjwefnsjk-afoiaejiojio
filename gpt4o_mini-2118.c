//GPT-4o-mini DATASET v1.0 Category: Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define GRID_SIZE 10
#define MAX_MINES 20

void initializeBoard(char board[GRID_SIZE][GRID_SIZE]);
void placeMines(char board[GRID_SIZE][GRID_SIZE], int mineCount);
void calculateHints(char board[GRID_SIZE][GRID_SIZE]);
void printBoard(char board[GRID_SIZE][GRID_SIZE], bool revealMines);
bool revealCell(char board[GRID_SIZE][GRID_SIZE], bool revealed[GRID_SIZE][GRID_SIZE], int row, int col);
bool checkWinState(bool revealed[GRID_SIZE][GRID_SIZE], char board[GRID_SIZE][GRID_SIZE]);
void clearScreen();

int main() {
    srand(time(NULL));
    
    char board[GRID_SIZE][GRID_SIZE];
    bool revealed[GRID_SIZE][GRID_SIZE] = { false };
    int mineCount = 0;
    int revealedCells = 0;
    bool gameOver = false;

    initializeBoard(board);
    placeMines(board, MAX_MINES);
    calculateHints(board);

    printf("Welcome to Minesweeper!\n");
    while (!gameOver && revealedCells < (GRID_SIZE * GRID_SIZE - MAX_MINES)) {
        clearScreen();
        printBoard(board, false);

        int row, col;
        printf("Enter row (0-%d) and column (0-%d): ", GRID_SIZE - 1, GRID_SIZE - 1);
        scanf("%d %d", &row, &col);

        if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE) {
            printf("Invalid input. Please try again.\n");
            continue;
        }

        if (revealed[row][col]) {
            printf("Cell already revealed. Please choose another cell.\n");
            continue;
        }

        gameOver = revealCell(board, revealed, row, col);
        revealedCells++;

        if (gameOver) {
            printf("Game Over! You hit a mine.\n");
        } else {
            if (checkWinState(revealed, board)) {
                printf("Congratulations! You've cleared the minefield!\n");
                break;
            }
        }
    }

    printBoard(board, true);
    return 0;
}

void initializeBoard(char board[GRID_SIZE][GRID_SIZE]) {
    for (int row = 0; row < GRID_SIZE; row++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            board[row][col] = '.';
        }
    }
}

void placeMines(char board[GRID_SIZE][GRID_SIZE], int mineCount) {
    int placed = 0;
    while (placed < mineCount) {
        int row = rand() % GRID_SIZE;
        int col = rand() % GRID_SIZE;

        if (board[row][col] != '*') {
            board[row][col] = '*';
            placed++;
        }
    }
}

void calculateHints(char board[GRID_SIZE][GRID_SIZE]) {
    for (int row = 0; row < GRID_SIZE; row++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            if (board[row][col] == '*') continue;

            int mineCount = 0;
            for (int r = row - 1; r <= row + 1; r++) {
                for (int c = col - 1; c <= col + 1; c++) {
                    if (r >= 0 && r < GRID_SIZE && c >= 0 && c < GRID_SIZE && board[r][c] == '*') {
                        mineCount++;
                    }
                }
            }
            if (mineCount > 0) {
                board[row][col] = '0' + mineCount; // Convert to char
            }
        }
    }
}

void printBoard(char board[GRID_SIZE][GRID_SIZE], bool revealMines) {
    printf("Current board:\n");
    for (int row = 0; row < GRID_SIZE; row++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            if (revealMines || board[row][col] != '*') {
                printf("%c ", board[row][col]);
            } else {
                printf(". "); // Hide mines if not revealing
            }
        }
        printf("\n");
    }
}

bool revealCell(char board[GRID_SIZE][GRID_SIZE], bool revealed[GRID_SIZE][GRID_SIZE], int row, int col) {
    if (board[row][col] == '*') {
        return true; // Game over
    }

    revealed[row][col] = true;
    return false; // Continue game
}

bool checkWinState(bool revealed[GRID_SIZE][GRID_SIZE], char board[GRID_SIZE][GRID_SIZE]) {
    for (int row = 0; row < GRID_SIZE; row++) {
        for (int col = 0; col < GRID_SIZE; col++) {
            if (board[row][col] != '*' && !revealed[row][col]) {
                return false;
            }
        }
    }
    return true; // All non-mine cells revealed
}

void clearScreen() {
    // System call to clear screen
    printf("\033[H\033[J");
}