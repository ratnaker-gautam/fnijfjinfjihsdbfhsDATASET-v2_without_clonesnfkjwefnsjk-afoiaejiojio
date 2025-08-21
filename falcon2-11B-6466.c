//Falcon2-11B DATASET v1.0 Category: Data structures visualization ; Style: multivariable
#include <stdio.h>

int main() {
    // Create a data structure to simulate a game of tic-tac-toe
    int board[3][3] = {0, 0, 0,
                     0, 0, 0,
                     0, 0, 0};

    // Fill the board with X and O symbols
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (i == 0 && j == 0) {
                board[i][j] = 'X';
            } else if (i == 0 && j == 1) {
                board[i][j] = 'O';
            } else if (i == 1 && j == 0) {
                board[i][j] = 'O';
            } else if (i == 1 && j == 1) {
                board[i][j] = 'X';
            } else if (i == 2 && j == 0) {
                board[i][j] = 'O';
            } else if (i == 2 && j == 1) {
                board[i][j] = 'X';
            } else if (i == 2 && j == 2) {
                board[i][j] = 'O';
            } else if (i == 0 && j == 2) {
                board[i][j] = 'X';
            } else if (i == 1 && j == 2) {
                board[i][j] = 'O';
            }
        }
    }

    // Print the board in a visually appealing way
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == 'X') {
                printf("X ");
            } else if (board[i][j] == 'O') {
                printf("O ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }

    // Check for a winning condition
    int winner = 0;
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        winner = board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        winner = board[0][2];
    }
    if (board[0][0] == board[1][0] && board[1][0] == board[2][0]) {
        winner = board[0][0];
    }
    if (board[0][2] == board[1][2] && board[1][2] == board[2][2]) {
        winner = board[0][2];
    }
    if (board[0][0] == board[0][1] && board[0][1] == board[0][2]) {
        winner = board[0][0];
    }
    if (board[1][0] == board[1][1] && board[1][1] == board[1][2]) {
        winner = board[1][0];
    }
    if (board[2][0] == board[2][1] && board[2][1] == board[2][2]) {
        winner = board[2][0];
    }
    if (winner!= 0) {
        printf("%c won!\n", winner);
    } else {
        printf("No winner!\n");
    }

    return 0;
}