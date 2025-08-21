//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: brave
#include <stdio.h>

int main() {
    // Create a C table game
    char board[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };

    // Print the initial board
    printf("Initial Board:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }

    // Define a function to check for a winning move
    int check_winner(int player, char board[3][3]) {
        int row_winner = 0;
        int col_winner = 0;
        int diag_winner = 0;

        // Check rows for a winning move
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
                row_winner = 1;
            }
        }

        // Check columns for a winning move
        for (int j = 0; j < 3; j++) {
            if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
                col_winner = 1;
            }
        }

        // Check diagonals for a winning move
        if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
            diag_winner = 1;
        } else if (board[2][0] == player && board[1][1] == player && board[0][2] == player) {
            diag_winner = 1;
        }

        // Check for a tie
        if (row_winner == 1 || col_winner == 1 || diag_winner == 1) {
            return 1;
        } else {
            return 0;
        }
    }

    // Play the game
    int player1 = 1;
    int player2 = 2;
    int game_over = 0;

    while (!game_over) {
        printf("Player %d's turn.\n", (player1 == 1)? "1" : "2");
        int x, y;
        scanf("%d %d", &x, &y);

        if (x > 2 || y > 2) {
            printf("Invalid input. Please enter a valid position between 1 and 3.\n");
        } else if (check_winner(player1, board)) {
            printf("Player %d wins!\n", player1);
            game_over = 1;
        } else if (check_winner(player2, board)) {
            printf("Player %d wins!\n", player2);
            game_over = 1;
        } else if (board[x - 1][y - 1]!= '-') {
            printf("Position already occupied. Please choose a different position.\n");
        } else {
            board[x - 1][y - 1] = player1;
            player1 = (player1 == 1)? 2 : 1;
        }
    }

    // Print the final board
    printf("Final Board:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}