//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: careful
// C Bingo Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Function to generate a random number
int generate_random_number() {
    return rand() % MAX_NUMBER + 1;
}

// Function to print a bingo board
void print_bingo_board(int board[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is on the board
int is_number_on_board(int number, int board[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == number) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to check if a row is complete
int is_row_complete(int board[BINGO_SIZE][BINGO_SIZE], int row) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (board[row][i] == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a column is complete
int is_column_complete(int board[BINGO_SIZE][BINGO_SIZE], int column) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (board[i][column] == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a diagonal is complete
int is_diagonal_complete(int board[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (board[i][i] == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a player has won
int is_player_won(int board[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (is_row_complete(board, i) || is_column_complete(board, i) || is_diagonal_complete(board)) {
            return 1;
        }
    }
    return 0;
}

int main() {
    // Initialize the board
    int board[BINGO_SIZE][BINGO_SIZE];
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Generate random numbers and place them on the board
    for (int i = 0; i < MAX_NUMBER; i++) {
        int number = generate_random_number();
        int row = rand() % BINGO_SIZE;
        int column = rand() % BINGO_SIZE;
        board[row][column] = number;
    }

    // Print the board
    print_bingo_board(board);

    // Check if a player has won
    if (is_player_won(board)) {
        printf("Player won!\n");
    } else {
        printf("Player lost.\n");
    }

    return 0;
}