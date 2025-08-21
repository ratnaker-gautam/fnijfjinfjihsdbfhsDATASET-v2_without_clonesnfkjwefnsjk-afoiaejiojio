//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: authentic
#include <stdio.h>

int main() {
    int board[8][8];

    // Initialize board
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = 0;
        }
    }

    // Print board
    printf("    0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < 8; i++) {
        printf(" %2d | ", i);
        for (int j = 0; j < 8; j++) {
            printf("%2d ", board[i][j]);
        }
        printf("\n");
    }

    printf("    0 1 2 3 4 5 6 7\n");

    // Check for checkers
    int checkers[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    int player_turn = 1;

    while (1) {
        printf("Player %d's turn:\n", player_turn);

        // Get input
        int row, col;
        printf("Enter row (0-7): ");
        scanf("%d", &row);
        printf("Enter column (0-7): ");
        scanf("%d", &col);

        // Check for valid move
        if (row < 0 || row > 7 || col < 0 || col > 7) {
            printf("Invalid move!\n");
        } else if (board[row][col]!= 0) {
            printf("Space already occupied!\n");
        } else {
            // Make move
            board[row][col] = player_turn;

            // Check for checkmate
            int opponent_turn = 1 - player_turn;
            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    if (board[i][j] == opponent_turn) {
                        if (i == 7 && j == 7) {
                            printf("Checkmate!\n");
                            break;
                        } else if (i < 7 && board[i + 1][j] == opponent_turn) {
                            printf("Check!\n");
                            break;
                        }
                    }
                }
                if (player_turn == 1) {
                    player_turn = 2;
                } else {
                    player_turn = 1;
                }
            }
        }

        // Flip player turn
        player_turn ^= 1;
    }

    return 0;
}