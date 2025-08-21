//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 4
#define TOTAL_PAIRS (SIZE * SIZE / 2)

void initializeBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]);
void shuffleBoard(int board[SIZE][SIZE]);
void displayBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]);
int checkMatch(int firstRow, int firstCol, int secondRow, int secondCol, int board[SIZE][SIZE]);
int isGameOver(int revealed[SIZE][SIZE]);

int main() {
    int board[SIZE][SIZE];
    int revealed[SIZE][SIZE] = {0}; // 0 = hidden, 1 = revealed
    int moves = 0;
    int firstRow, firstCol, secondRow, secondCol;
    int firstChoice, secondChoice;

    srand(time(NULL));
    initializeBoard(board, revealed);
    shuffleBoard(board);

    printf("Welcome to the Memory Game!\n");

    while (!isGameOver(revealed)) {
        displayBoard(board, revealed);

        // First choice
        printf("Enter your first choice (row and column): ");
        scanf("%d %d", &firstRow, &firstCol);
        if (revealed[firstRow][firstCol] == 1) {
            printf("This position is already revealed!\n");
            continue;
        }
        revealed[firstRow][firstCol] = 1; // Reveal the first choice
        displayBoard(board, revealed);
        firstChoice = board[firstRow][firstCol];

        // Second choice
        printf("Enter your second choice (row and column): ");
        scanf("%d %d", &secondRow, &secondCol);
        if (revealed[secondRow][secondCol] == 1) {
            printf("This position is already revealed!\n");
            revealed[firstRow][firstCol] = 0; // Hide the first choice again
            continue;
        }
        revealed[secondRow][secondCol] = 1; // Reveal the second choice
        displayBoard(board, revealed);
        secondChoice = board[secondRow][secondCol];

        moves++;

        // Check for a match
        if (checkMatch(firstRow, firstCol, secondRow, secondCol, board)) {
            printf("You've found a match!\n");
        } else {
            printf("Not a match! Try again...\n");
            // Hide both choices after a short delay
            sleep(1);
            revealed[firstRow][firstCol] = 0;
            revealed[secondRow][secondCol] = 0;
        }

        printf("Moves: %d\n", moves);
    }

    printf("Congratulations! You've matched all pairs in %d moves!\n", moves);
    return 0;
}

void initializeBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    int num = 1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = (num <= TOTAL_PAIRS) ? num++ : 0;
            revealed[i][j] = 0; // All cells are hidden initially
        }
    }
}

void shuffleBoard(int board[SIZE][SIZE]) {
    for (int i = SIZE * SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        // Swap board[i] and board[j]
        for (int k = 0; k < 2; k++) {
            int temp = board[i / SIZE][i % SIZE];
            board[i / SIZE][i % SIZE] = board[j / SIZE][j % SIZE];
            board[j / SIZE][j % SIZE] = temp;
        }
    }
}

void displayBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    printf("\nBoard:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf("%d\t", board[i][j]);
            } else {
                printf("X\t"); // Hidden cell
            }
        }
        printf("\n");
    }
}

int checkMatch(int firstRow, int firstCol, int secondRow, int secondCol, int board[SIZE][SIZE]) {
    return board[firstRow][firstCol] == board[secondRow][secondCol];
}

int isGameOver(int revealed[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j] == 0) {
                return 0; // At least one cell is still hidden
            }
        }
    }
    return 1; // All cells revealed
}