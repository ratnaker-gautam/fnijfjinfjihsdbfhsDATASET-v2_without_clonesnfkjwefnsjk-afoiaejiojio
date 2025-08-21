//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: brave
#include <stdio.h>

int main() {
    int board[3][3] = {0};
    int player, move, win;
    int i, j;

    // Print board
    printf("   |   |   \n");
    printf(" %d | %d | %d \n", board[0][0], board[0][1], board[0][2]);
    printf("   |   |   \n");
    printf("   |   |   \n");

    // Start game
    do {
        // Get player's move
        printf("Player 1, make your move: ");
        scanf("%d", &move);

        // Check if move is valid
        if (move < 1 || move > 9) {
            printf("Invalid move!\n");
            continue;
        }

        // Update board
        board[1 - player][move - 1] = player;

        // Check for a winner
        win = check_winner(board);
        if (win == 1) {
            printf("Player 1 wins!\n");
            break;
        } else if (win == 2) {
            printf("Player 2 wins!\n");
            break;
        }

        // Change players
        player = 1 - player;

    } while (1);

    return 0;
}

// Check for a winner
int check_winner(int board[3][3]) {
    int i, j;
    int win = 0;

    // Check rows
    for (i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0]!= 0) {
            win = 1;
        }
    }

    // Check columns
    for (i = 0; i < 3; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i]!= 0) {
            win = 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0]!= 0) {
        win = 1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2]!= 0) {
        win = 1;
    }

    return win;
}