//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Initialize board
    int board[3][3] = {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };

    // Define possible moves
    char moves[3][3] = {
        { 'A', 'B', 'C' },
        { 'D', 'E', 'F' },
        { 'G', 'H', 'I' }
    };

    // Function to evaluate board state
    int evaluateBoard(int board[][3]) {
        int count = 0;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == 0) {
                    continue;
                } else if (board[i][j] == board[i][j]) {
                    count++;
                } else if (board[i][j] == board[j][i]) {
                    count++;
                } else if (board[i][j] == board[i / 2][j / 2]) {
                    count++;
                } else {
                    continue;
                }
            }
        }

        return count;
    }

    // Function to make move
    int makeMove(int board[][3], int player, char move) {
        // Check if move is valid
        if (move >= 'A' && move <= 'I') {
            int row = 0;
            int col = 0;

            // Get row and column indices
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (board[i][j] == 0) {
                        row = i;
                        col = j;
                        break;
                    }
                }
            }

            // Check if move is valid
            if (board[row][col] == 0) {
                // Make move
                board[row][col] = player;

                // Check for win
                if (evaluateBoard(board) == 9) {
                    printf("Player %d wins!\n", player);
                    return 1;
                }
            }
        }

        return 0;
    }

    // Main game loop
    while (1) {
        // Print board
        printf("Tic Tac Toe\n");
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                printf("%c ", moves[i][j]);
            }
            printf("\n");
        }
        printf("\n");

        // Get player input
        char player;
        printf("Player 1: ");
        scanf(" %c", &player);

        // Make move
        int move;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == 0) {
                    printf("Player %c: ", player);
                    scanf(" %c", &move);
                    if (makeMove(board, player, move)) {
                        break;
                    }
                }
            }
            if (makeMove(board, player, move)) {
                break;
            }
        }

        // Switch players
        if (player == 'X') {
            player = 'O';
        } else {
            player = 'X';
        }
    }

    return 0;
}