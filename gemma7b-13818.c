//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT -1

int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
    {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
    {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}
};

int get_available_spot() {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (board[row][col] == EMPTY_SPOT) {
                return row * BOARD_SIZE + col;
            }
        }
    }

    return -1;
}

int make_move(int move) {
    if (board[move / BOARD_SIZE][move % BOARD_SIZE] != EMPTY_SPOT) {
        return -1;
    }

    board[move / BOARD_SIZE][move % BOARD_SIZE] = 1;
    return 0;
}

int check_win(int player) {
    // Check rows
    for (int row = 0; row < BOARD_SIZE; row++) {
        if (board[row][0] == player && board[row][1] == player && board[row][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (int col = 0; col < BOARD_SIZE; col++) {
        if (board[0][col] == player && board[1][col] == player && board[2][col] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }

    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return 1;
    }

    return 0;
}

int main() {
    int move = 0;
    int player = 1;

    srand(time(NULL));

    // Initialize the board
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            board[row][col] = EMPTY_SPOT;
        }
    }

    // Game loop
    while (!check_win(player) && get_available_spot() != -1) {
        // Get the move
        move = get_available_spot();

        // Make the move
        make_move(move);

        // Switch player
        player *= -1;
    }

    // Check if the player won or it's a draw
    if (check_win(player) == 1) {
        printf("Player %d won!", player);
    } else {
        printf("It's a draw!");
    }

    return 0;
}