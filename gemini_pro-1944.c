//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

int board[BOARD_SIZE][BOARD_SIZE];

int check_win(int player) {
    int i, j;

    // Check rows
    for (i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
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

int minimax(int depth, int player) {
    int i, j;
    int best_score = -1000;
    int score;

    // Check if the game is over
    if (check_win(1)) {
        return 10;
    }
    if (check_win(2)) {
        return -10;
    }

    // If the game is not over, explore all possible moves
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                // Place a move
                board[i][j] = player;

                // Recursively call minimax
                score = minimax(depth + 1, 3 - player);

                // Undo the move
                board[i][j] = 0;

                // Update the best score
                if (score > best_score) {
                    best_score = score;
                }
            }
        }
    }

    return best_score;
}

int get_best_move(int player) {
    int i, j;
    int best_score = -1000;
    int best_move_i = -1;
    int best_move_j = -1;

    // Explore all possible moves
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                // Place a move
                board[i][j] = player;

                // Recursively call minimax
                int score = minimax(0, 3 - player);

                // Undo the move
                board[i][j] = 0;

                // Update the best score
                if (score > best_score) {
                    best_score = score;
                    best_move_i = i;
                    best_move_j = j;
                }
            }
        }
    }

    return best_move_i * BOARD_SIZE + best_move_j;
}

int main() {
    int player = 1;
    int move;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Game loop
    while (1) {
        // Get the player's move
        if (player == 1) {
            printf("Enter your move (row, column): ");
            scanf("%d %d", &move, &move);
        } else {
            move = get_best_move(2);
        }

        // Place the move on the board
        board[move / BOARD_SIZE][move % BOARD_SIZE] = player;

        // Check if the game is over
        if (check_win(1)) {
            printf("Player 1 wins!\n");
            break;
        } else if (check_win(2)) {
            printf("Player 2 wins!\n");
            break;
        }

        // Switch players
        player = 3 - player;
    }

    return 0;
}