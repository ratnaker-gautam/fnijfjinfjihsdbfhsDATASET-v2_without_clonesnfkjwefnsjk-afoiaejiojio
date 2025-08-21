//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 9

// The names for the Sudoku boardsmates. They may not help, but they sure are cute!
const char *names[SIZE] = {
    "Peter", "Tina", "Johnny", "Wendy", "Luke", "Cathy", "Bruce", "Alice", "Sam"};

void printBoard(int board[SIZE][SIZE]) {
    printf("\nHere's the Sudoku board, looking dapper:\n");
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (board[row][col] == 0) {
                printf(" . "); // Empty spaces are like bad jokes – they need filling!
            } else {
                printf(" %d ", board[row][col]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {
    // Checking the row and column as if they were in a sitcom!
    for (int x = 0; x < SIZE; x++) {
        if (board[row][x] == num || board[x][col] == num) {
            return false; // Tell that number to stop stealing the spotlight!
        }
    }

    // Check the 3x3 box: it's like sharing a small pizza!
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int r = 0; r < 3; r++) {
        for (int d = 0; d < 3; d++) {
            if (board[r + startRow][d + startCol] == num) {
                return false; // Number, you're WAY too popular!
            }
        }
    }
    return true;
}

bool solveSudoku(int board[SIZE][SIZE]) {
    int row, col; // Looking for troublesome little numbers
    bool foundEmpty = false;

    // Are we missing a number, or did we accidentally gift-wrap the puzzle?
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (board[row][col] == 0) {
                foundEmpty = true;
                break; // We found a hole in our comedy routine!
            }
        }
        if (foundEmpty) {
            break;
        }
    }

    // If we looked and looked but found no empty spaces, we're done here!
    if (!foundEmpty) {
        return true; // Hooray! The puzzle is solved, let's throw a party!
    }

    // Let's unleash the numbers 1-9 into the world!
    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num; // Adding a lovable number to our family of characters!

            if (solveSudoku(board)) {
                return true; // One of our characters has a happy ending!
            }

            board[row][col] = 0; // Oops! That number's not so great after all, let’s try again!
        }
    }
    return false; // Cue the sad trombone—no solution this time!
}

int main() {
    int board[SIZE][SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}};

    printf("Welcome to the Wacky World of Sudoku Solver!\n\n");

    printf("Here’s our original board:\n");
    printBoard(board);

    if (solveSudoku(board)) {
        printf("Puzzle solved! Time to pop some confetti!\n");
        printBoard(board);
    } else {
        printf("Alas! No solution found – cue the dramatic music!\n");
    }

    return 0;
}