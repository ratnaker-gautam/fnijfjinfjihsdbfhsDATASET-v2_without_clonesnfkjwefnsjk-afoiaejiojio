//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_BINGO_CELLS 25
#define BINGO_BOARD_SIZE 5
#define BINGO_BOARD_DIM 5

// Function to generate a random number between 1 and 75
int get_random_number() {
    return (rand() % 75) + 1;
}

// Function to print the bingo board
void print_board(int board[BINGO_BOARD_DIM][BINGO_BOARD_DIM]) {
    for (int i = 0; i < BINGO_BOARD_DIM; i++) {
        for (int j = 0; j < BINGO_BOARD_DIM; j++) {
            printf("%3d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the player has won
int check_win(int board[BINGO_BOARD_DIM][BINGO_BOARD_DIM]) {
    for (int i = 0; i < BINGO_BOARD_DIM; i++) {
        if (board[i][0] && board[i][1] && board[i][2] && board[i][3] && board[i][4]) {
            return 1;
        }
    }
    for (int i = 0; i < BINGO_BOARD_DIM; i++) {
        if (board[0][i] && board[1][i] && board[2][i] && board[3][i] && board[4][i]) {
            return 1;
        }
    }
    return 0;
}

// Function to mark a number on the board
void mark_number(int board[BINGO_BOARD_DIM][BINGO_BOARD_DIM], int number) {
    for (int i = 0; i < BINGO_BOARD_DIM; i++) {
        for (int j = 0; j < BINGO_BOARD_DIM; j++) {
            if (board[i][j] == number) {
                board[i][j] = 0;
            }
        }
    }
}

int main() {
    // Initialize the board
    int board[BINGO_BOARD_DIM][BINGO_BOARD_DIM];
    for (int i = 0; i < BINGO_BOARD_DIM; i++) {
        for (int j = 0; j < BINGO_BOARD_DIM; j++) {
            board[i][j] = get_random_number();
        }
    }

    // Print the board
    print_board(board);

    // Mark numbers on the board
    while (1) {
        int number = get_random_number();
        mark_number(board, number);
        print_board(board);
        if (check_win(board)) {
            printf("Congratulations, you won!\n");
            break;
        }
    }

    return 0;
}