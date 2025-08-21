//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE];

int check_winner(char player) {
    int i, j;

    // Check rows
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] != player) {
                break;
            }
        }
        if (j == BOARD_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[j][i] != player) {
                break;
            }
        }
        if (j == BOARD_SIZE) {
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

int minimax(int depth, char player) {
    int best_score;
    int score;
    int i, j;

    // Check if there is a winner
    if (check_winner('X')) {
        return -1;
    } else if (check_winner('O')) {
        return 1;
    } else if (depth == 0) {
        return 0;
    }

    // Maximize for X, minimize for O
    if (player == 'X') {
        best_score = -2;
    } else {
        best_score = 2;
    }

    // Try all possible moves
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = player;

                score = minimax(depth - 1, player == 'X' ? 'O' : 'X');

                if (player == 'X') {
                    if (score > best_score) {
                        best_score = score;
                    }
                } else {
                    if (score < best_score) {
                        best_score = score;
                    }
                }

                board[i][j] = ' ';
            }
        }
    }

    return best_score;
}

int main() {
    int i, j;

    // Initialize the board
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }

    // Main game loop
    while (1) {
        // Print the board
        printf("Current board:\n");
        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BOARD_SIZE; j++) {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Get the player's move
        printf("Enter your move (row, column): ");
        scanf("%d %d", &i, &j);

        // Check if the move is valid
        if (i < 0 || i >= BOARD_SIZE || j < 0 || j >= BOARD_SIZE || board[i][j] != ' ') {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Make the move
        board[i][j] = 'X';

        // Check if the player won
        if (check_winner('X')) {
            printf("You win!\n");
            break;
        }

        // Get the AI's move
        int best_score = -2;
        int best_move_i = -1;
        int best_move_j = -1;
        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O';

                    int score = minimax(2, 'O');

                    if (score > best_score) {
                        best_score = score;
                        best_move_i = i;
                        best_move_j = j;
                    }

                    board[i][j] = ' ';
                }
            }
        }

        // Make the move
        board[best_move_i][best_move_j] = 'O';

        // Check if the AI won
        if (check_winner('O')) {
            printf("AI wins!\n");
            break;
        }
    }

    return 0;
}