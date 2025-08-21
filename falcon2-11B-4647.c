//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int player = 1; // 1 = X, 2 = O

int checkWin(int board[3][3], int player) {
    if (board[0][0] == board[0][1] && board[0][1] == board[0][2])
        return player;
    if (board[1][0] == board[1][1] && board[1][1] == board[1][2])
        return player;
    if (board[2][0] == board[2][1] && board[2][1] == board[2][2])
        return player;

    if (board[0][0] == board[1][0] && board[1][0] == board[2][0])
        return player;
    if (board[0][1] == board[1][1] && board[1][1] == board[2][1])
        return player;
    if (board[0][2] == board[1][2] && board[1][2] == board[2][2])
        return player;

    return 0;
}

void printBoard(int board[3][3]) {
    printf("   0 | 1 | 2\n");
    printf("---+---+---\n");
    printf("   3 | 4 | 5\n");
    printf("---+---+---\n");
    printf("   6 | 7 | 8\n");
}

int main() {
    int board[3][3];

    // Initialize the board
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = 0;
        }
    }

    // Print the initial board
    printBoard(board);

    // Main game loop
    while (1) {
        // Print the current board
        printBoard(board);

        // Check for a win
        if (checkWin(board, player)) {
            printf("Player %d wins!\n", player);
            break;
        }

        // Prompt player to make move
        printf("Player %d, enter a position (0-2): ", player == 1? "X" : "O");
        int move;
        scanf("%d", &move);

        move--; // Move from 0-2 to 0-1

        // Check if move is valid
        if (move < 0 || move > 2 || board[move / 3][move % 3]) {
            printf("Invalid move, try again\n");
            continue;
        }

        // Make move and switch players
        board[move / 3][move % 3] = player;
        player = player == 1? 2 : 1;

        // Print updated board
        printBoard(board);
    }

    return 0;
}