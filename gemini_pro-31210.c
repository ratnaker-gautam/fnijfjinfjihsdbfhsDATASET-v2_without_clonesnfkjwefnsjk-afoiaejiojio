//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3

char board[ROWS][COLS];

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_winner() {
    // Check rows
    for (int i = 0; i < ROWS; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    // Check columns
    for (int j = 0; j < COLS; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return board[0][j];
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    // Check for tie
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ' ') {
                return -1;
            }
        }
    }

    return 0;
}

int play_recursive(int player) {
    // Print the current board
    print_board();

    // Check if there is a winner
    int winner = check_winner();
    if (winner != -1) {
        if (winner == 'X') {
            printf("Player 1 wins!\n");
        } else if (winner == 'O') {
            printf("Player 2 wins!\n");
        } else {
            printf("Tie!\n");
        }
        return winner;
    }

    // Get the player's move
    int row, col;
    printf("Player %d, enter your move (row, col): ", player);
    scanf("%d%d", &row, &col);

    // Check if the move is valid
    if (board[row][col] != ' ') {
        printf("Invalid move!\n");
        return play_recursive(player);
    }

    // Place the player's symbol on the board
    if (player == 1) {
        board[row][col] = 'X';
    } else {
        board[row][col] = 'O';
    }

    // Switch to the other player
    int next_player = (player % 2) + 1;

    // Play the next move
    return play_recursive(next_player);
}

int main() {
    // Initialize the board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = ' ';
        }
    }

    // Play the game
    play_recursive(1);

    return 0;
}