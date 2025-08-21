//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: unmistakable
#include <stdio.h>

int main() {
    char table[10][10] = {0}; // Create an array to represent the game table
    int player1Score = 0; // Variable to keep track of player1's score
    int player2Score = 0; // Variable to keep track of player2's score

    // Function to move a piece on the board
    void move(int x, int y, char player) {
        if (x < 0 || x > 9 || y < 0 || y > 9) {
            printf("Invalid move! Please try again.\n");
            return;
        }
        table[x][y] = player;
        if (player == 'X') {
            player1Score++;
        } else {
            player2Score++;
        }
        printf("Player %c has moved to (%d, %d).\n", player, x, y);
    }

    // Function to check if the game is over
    int isGameOver() {
        int winner = 0;
        int count = 0;
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (table[i][j] == 'X' && count == 3) {
                    winner = 1;
                    break;
                } else if (table[i][j] == 'O' && count == 3) {
                    winner = 2;
                    break;
                } else if (table[i][j] == 'X') {
                    count++;
                } else if (table[i][j] == 'O') {
                    count = 0;
                }
            }
        }
        if (winner == 1) {
            printf("Player 1 wins!\n");
        } else if (winner == 2) {
            printf("Player 2 wins!\n");
        }
        return winner;
    }

    // Main game loop
    while (1) {
        // Prompt the players to enter their moves
        printf("Player 1, enter your move (x, y): ");
        int x, y;
        scanf("%d %d", &x, &y);
        char player;
        scanf(" %c", &player);
        if (player == 'X') {
            move(x, y, 'X');
        } else {
            move(x, y, 'O');
        }

        // Check if the game is over
        if (isGameOver()!= 0) {
            break;
        }
    }

    return 0;
}