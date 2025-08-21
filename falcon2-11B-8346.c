//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int check_winner(int board[3][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] == 1) {
                return 1; // X wins
            }
            if (board[i][j] == 2) {
                return 2; // O wins
            }
        }
    }
    return 0; // No winner
}

int get_move(int board[3][3], int player) {
    int row, col;
    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            if (board[row][col] == 0) {
                board[row][col] = player;
                return row * 3 + col; // Return the position
            }
        }
    }
    return -1; // No valid move
}

int main() {
    int board[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    int player, turn;
    srand(time(NULL)); // Initialize random seed

    printf("Welcome to Tic Tac Toe!\n");
    printf("Player 1 will be X, Player 2 will be O.\n");

    while (1) {
        turn = (rand() % 2) + 1; // Randomly choose turn
        if (turn == 1) {
            player = 1; // Player 1 is X
        } else {
            player = 2; // Player 2 is O
        }
        printf("Player %d's turn.\n", player);

        if (check_winner(board) == 1) {
            printf("Player 1 wins!\n");
            break;
        } else if (check_winner(board) == 2) {
            printf("Player 2 wins!\n");
            break;
        }

        printf("Choose a position (0-%d): ", 9);
        int move = get_move(board, player);
        if (move == -1) {
            printf("No valid move.\n");
        } else {
            board[move / 3][move % 3] = player;
            printf("Placing %c at position %d.\n", (player == 1)? 'X' : 'O', move);
        }

        if (turn % 2 == 1) { // Switch turn after each even turn
            turn = (rand() % 2) + 1;
        } else {
            turn++;
        }
    }

    return 0;
}