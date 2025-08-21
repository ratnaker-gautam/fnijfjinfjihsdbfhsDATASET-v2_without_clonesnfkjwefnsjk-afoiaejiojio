//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 4
#define COLS 4
#define TOTAL_CARDS (ROWS * COLS)

void initializeBoard(int board[ROWS][COLS]);
void shuffleCards(int board[ROWS][COLS]);
void printBoard(int board[ROWS][COLS], int revealed[ROWS][COLS]);
int isMatch(int first, int second);
void revealCard(int board[ROWS][COLS], int revealed[ROWS][COLS], int row, int col);
int isBoardFull(int revealed[ROWS][COLS]);
int getValidInput();

int main() {
    int board[ROWS][COLS];
    int revealed[ROWS][COLS] = { {0} };
    int attempts = 0, matchCount = 0;

    initializeBoard(board);
    shuffleCards(board);

    while (matchCount < TOTAL_CARDS / 2) {
        printBoard(board, revealed);
        printf("\nMatch Count: %d\n", matchCount);
        
        printf("Select first card (row col): ");
        int firstRow = getValidInput();
        int firstCol = getValidInput();
        revealCard(board, revealed, firstRow, firstCol);
        printBoard(board, revealed);
        
        printf("Select second card (row col): ");
        int secondRow = getValidInput();
        int secondCol = getValidInput();
        revealCard(board, revealed, secondRow, secondCol);
        printBoard(board, revealed);
        
        attempts++;
        if (isMatch(board[firstRow][firstCol], board[secondRow][secondCol])) {
            printf("Match found!\n");
            matchCount++;
        } else {
            printf("No match. Try again.\n");
            revealed[firstRow][firstCol] = 0; // Hide the first card
            revealed[secondRow][secondCol] = 0; // Hide the second card
        }
    }

    printf("Congratulations! You've found all matches in %d attempts.\n", attempts);
    return 0;
}

void initializeBoard(int board[ROWS][COLS]) {
    int numPairs = TOTAL_CARDS / 2;
    int num = 1; // Numbers to use on cards

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (num > numPairs) {
                num = 1; // Reset to 1 after reaching numPairs
            }
            board[i][j] = num++;
        }
    }
}

void shuffleCards(int board[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < TOTAL_CARDS; i++) {
        int randRow1 = rand() % ROWS;
        int randCol1 = rand() % COLS;
        int randRow2 = rand() % ROWS;
        int randCol2 = rand() % COLS;
        // Swap cards
        int temp = board[randRow1][randCol1];
        board[randRow1][randCol1] = board[randRow2][randCol2];
        board[randRow2][randCol2] = temp;
    }
}

void printBoard(int board[ROWS][COLS], int revealed[ROWS][COLS]) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (revealed[i][j]) {
                printf("[%d] ", board[i][j]);
            } else {
                printf("[ ] "); // Hidden card
            }
        }
        printf("\n");
    }
}

int isMatch(int first, int second) {
    return first == second;
}

void revealCard(int board[ROWS][COLS], int revealed[ROWS][COLS], int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        revealed[row][col] = 1; // Mark card as revealed
    } else {
        printf("Invalid coordinates. Try again.\n");
    }
}

int isBoardFull(int revealed[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (!revealed[i][j]) {
                return 0; // Not full
            }
        }
    }
    return 1; // Board is full
}

int getValidInput() {
    int num;
    while (1) {
        scanf("%d", &num);
        if (num >= 0 && num < ROWS) {
            break; // Valid input
        } else {
            printf("Invalid input. Please enter a number between 0 and %d: ", ROWS - 1);
        }
    }
    return num;
}