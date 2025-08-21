//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 9
#define INF 1000000000

// Function to check if a given Sudoku board is valid
bool is_valid_sudoku(int board[MAX_SIZE][MAX_SIZE]) {
    // Check rows
    for (int i = 0; i < MAX_SIZE; i++) {
        int current_num = board[i][0];
        for (int j = 1; j < MAX_SIZE; j++) {
            if (board[i][j] == current_num) {
                return false;
            }
        }
    }

    // Check columns
    for (int j = 0; j < MAX_SIZE; j++) {
        int current_num = board[0][j];
        for (int i = 1; i < MAX_SIZE; i++) {
            if (board[i][j] == current_num) {
                return false;
            }
        }
    }

    // Check 3x3 boxes
    for (int i = 0; i < MAX_SIZE/3; i++) {
        for (int j = 0; j < MAX_SIZE/3; j++) {
            int current_num = board[i*3][j*3];
            for (int k = 1; k < 3; k++) {
                for (int l = 1; l < 3; l++) {
                    if (board[i*3+k][j*3+l] == current_num) {
                        return false;
                    }
                }
            }
        }
    }

    return true;
}

// Function to solve a Sudoku puzzle
bool solve_sudoku(int board[MAX_SIZE][MAX_SIZE]) {
    // Find the first empty cell
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 0) {
                int current_num = 1;

                // Try all possible numbers from 1 to 9
                while (is_valid_sudoku(board)) {
                    board[i][j] = current_num;
                    current_num++;
                }

                // If we can't find a valid solution, return false
                if (!is_valid_sudoku(board)) {
                    return false;
                }

                // We found a solution, so we can break out of the loop
                break;
            }
        }
    }

    // If we reach here, we have a valid solution
    return true;
}

int main() {
    int board[MAX_SIZE][MAX_SIZE] = {{0,0,0,0,0,0,0,0,0},
                                {0,0,0,0,0,0,0,0,0},
                                {0,0,0,0,0,0,0,0,0},
                                {0,0,0,0,0,0,0,0,0},
                                {0,0,0,0,0,0,0,0,0},
                                {0,0,0,0,0,0,0,0,0},
                                {0,0,0,0,0,0,0,0,0},
                                {0,0,0,0,0,0,0,0,0},
                                {0,0,0,0,0,0,0,0,0}};

    if (solve_sudoku(board)) {
        printf("Sudoku solved!\n");
        for (int i = 0; i < MAX_SIZE; i++) {
            for (int j = 0; j < MAX_SIZE; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found.\n");
    }

    return 0;
}