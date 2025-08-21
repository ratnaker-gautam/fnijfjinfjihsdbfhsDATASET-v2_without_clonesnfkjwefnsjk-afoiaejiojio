//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Donald Knuth
/* Donald Knuth's Tic Tac Toe AI in C */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    char board[9];
    int player = 1, ai = 2;
    char current_player;
    int move;

    // Initialize the board
    for (int i = 0; i < 9; i++) {
        board[i] = '.';
    }

    // Game loop
    while (1) {
        // Print the current board
        for (int i = 0; i < 9; i++) {
            printf("%c ", board[i]);
            if ((i + 1) % 3 == 0) {
                printf("\n");
            }
        }

        // Get the current player
        current_player = (player == 1 ? 'X' : 'O');

        // Get the AI's move
        move = rand() % 9;

        // Check if the move is valid
        if (board[move] == '.') {
            // Make the move
            board[move] = current_player;

            // Check if the game is over
            if (check_game_over(board, player)) {
                printf("Game Over! %c wins.\n", current_player);
                break;
            }

            // Switch players
            player = (player == 1 ? 2 : 1);
        }
    }

    return 0;
}

// Function to check if the game is over
int check_game_over(char board[9], int player) {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i] == player && board[i + 3] == player && board[i + 6] == player) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < 3; i++) {
        if (board[i * 3] == player && board[i * 3 + 1] == player && board[i * 3 + 2] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0] == player && board[4] == player && board[8] == player) {
        return 1;
    }
    if (board[2] == player && board[4] == player && board[6] == player) {
        return 1;
    }

    // Check if the board is full
    for (int i = 0; i < 9; i++) {
        if (board[i] == '.') {
            return 0;
        }
    }

    // Draw
    return -1;
}