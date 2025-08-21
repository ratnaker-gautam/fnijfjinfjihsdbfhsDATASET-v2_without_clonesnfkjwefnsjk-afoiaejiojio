//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_VALUE 9

// Function to print the Sudoku board
void print_board(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a row
int is_valid_row(int board[MAX_SIZE][MAX_SIZE], int row, int num) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a column
int is_valid_col(int board[MAX_SIZE][MAX_SIZE], int col, int num) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a 3x3 box
int is_valid_box(int board[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    int i, j;
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku board
int solve_sudoku(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j, num;
    int empty_row, empty_col;

    // Find the first empty cell
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 0) {
                empty_row = i;
                empty_col = j;
                break;
            }
        }
        if (empty_row!= -1 && empty_col!= -1) {
            break;
        }
    }

    // Fill in the empty cell with the first valid number
    num = 1;
    while (!is_valid_row(board, empty_row, num) ||!is_valid_col(board, empty_col, num) ||!is_valid_box(board, empty_row, empty_col, num)) {
        num++;
    }
    board[empty_row][empty_col] = num;

    // Recursively solve the rest of the board
    if (solve_sudoku(board)) {
        return 1;
    } else {
        board[empty_row][empty_col] = 0;
        return 0;
    }
}

// Function to generate a random Sudoku board
void generate_board(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = rand() % MAX_VALUE + 1;
        }
    }
}

int main() {
    int board[MAX_SIZE][MAX_SIZE];

    // Generate a random Sudoku board
    generate_board(board);

    // Print the initial board
    printf("Initial board:\n");
    print_board(board);

    // Solve the Sudoku board
    if (solve_sudoku(board)) {
        printf("\nSolved board:\n");
        print_board(board);
    } else {
        printf("\nBoard cannot be solved.\n");
    }

    return 0;
}