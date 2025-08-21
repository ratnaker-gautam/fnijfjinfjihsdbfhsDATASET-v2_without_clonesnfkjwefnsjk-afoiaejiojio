//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 3
#define X 'X'
#define O 'O'
#define EMPTY ' '

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn = 0;
    char winner = ' ';

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    // Print the board
    printf("   1 | 2 | 3\n");
    printf("  ----------\n");
    printf("  4 | 5 | 6\n");
    printf("  ----------\n");
    printf("  7 | 8 | 9\n");

    // Play the game
    while (winner == ' ') {
        // Print the current board
        printf("\nCurrent board:\n");
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Ask for a move
        if (turn == 0) {
            printf("Enter a move for X (1-9): ");
        } else {
            printf("Enter a move for O (1-9): ");
        }
        int move;
        scanf("%d", &move);
        int row = move / 3;
        int col = move % 3;
        if (turn == 0) {
            board[row][col] = X;
            turn = 1;
        } else {
            board[row][col] = O;
            turn = 0;
        }

        // Check for a winner
        if (board[0][0] == X && board[0][1] == X && board[0][2] == X) {
            winner = X;
        } else if (board[0][0] == O && board[0][1] == O && board[0][2] == O) {
            winner = O;
        } else if (board[1][0] == X && board[1][1] == X && board[1][2] == X) {
            winner = X;
        } else if (board[1][0] == O && board[1][1] == O && board[1][2] == O) {
            winner = O;
        } else if (board[2][0] == X && board[2][1] == X && board[2][2] == X) {
            winner = X;
        } else if (board[2][0] == O && board[2][1] == O && board[2][2] == O) {
            winner = O;
        } else if (board[0][0] == X && board[1][0] == X && board[2][0] == X) {
            winner = X;
        } else if (board[0][0] == O && board[1][0] == O && board[2][0] == O) {
            winner = O;
        } else if (board[0][1] == X && board[1][1] == X && board[2][1] == X) {
            winner = X;
        } else if (board[0][1] == O && board[1][1] == O && board[2][1] == O) {
            winner = O;
        } else if (board[0][2] == X && board[1][2] == X && board[2][2] == X) {
            winner = X;
        } else if (board[0][2] == O && board[1][2] == O && board[2][2] == O) {
            winner = O;
        } else if (board[0][0] == X && board[1][1] == X && board[2][2] == X) {
            winner = X;
        } else if (board[0][0] == O && board[1][1] == O && board[2][2] == O) {
            winner = O;
        } else if (board[0][2] == X && board[1][1] == X && board[2][0] == X) {
            winner = X;
        } else if (board[0][2] == O && board[1][1] == O && board[2][0] == O) {
            winner = O;
        }
    }

    // Print the winner
    if (winner == X) {
        printf("X wins!\n");
    } else if (winner == O) {
        printf("O wins!\n");
    } else {
        printf("Draw!\n");
    }

    return 0;
}