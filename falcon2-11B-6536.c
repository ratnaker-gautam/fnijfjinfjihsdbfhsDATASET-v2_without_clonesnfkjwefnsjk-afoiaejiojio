//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Global Variables
int board[8][8];
int currentPlayer = 1; // 1 for white, 2 for black

// Function to print the board
void printBoard() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%c", (board[i][j] + 'a') + 'A');
        }
        printf("\n");
    }
}

// Function to take a move from the user
int takeMove(int x, int y) {
    if (board[x][y]!= 0) {
        printf("Invalid move! Try again.\n");
        return 0;
    } else {
        board[x][y] = currentPlayer;
        return 1;
    }
}

// Function to check if a player has won the game
int checkWin(int player) {
    int count = 0;

    // Check for horizontal wins
    for (int i = 0; i < 8; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            count++;
            if (count > 1) {
                printf("%d has won the game!\n", player);
                return 1;
            }
        }
    }

    // Check for vertical wins
    for (int i = 0; i < 8; i++) {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            count++;
            if (count > 1) {
                printf("%d has won the game!\n", player);
                return 1;
            }
        }
    }

    // Check for diagonal wins
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        count++;
        if (count > 1) {
            printf("%d has won the game!\n", player);
            return 1;
        }
    }

    if (board[0][7] == player && board[1][6] == player && board[2][5] == player) {
        count++;
        if (count > 1) {
            printf("%d has won the game!\n", player);
            return 1;
        }
    }

    return 0;
}

// Function to check if the game is a draw
int checkDraw() {
    int count = 0;

    // Check for all cells occupied
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == 0) {
                count++;
            }
        }
    }

    if (count == 64) {
        printf("The game is a draw!\n");
        return 1;
    }

    return 0;
}

int main() {
    // Initializing the board
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = 0;
        }
    }

    // Main loop of the game
    while (1) {
        // Print the current board
        printf("Current Board:\n");
        printBoard();

        // Prompt the user to take a move
        printf("Player %d's turn. Please enter your move (x y):\n", currentPlayer);
        int x, y;
        scanf("%d %d", &x, &y);

        // Take the move from the user
        if (takeMove(x, y)) {
            // Check if the player has won the game
            if (checkWin(currentPlayer)) {
                printf("Game Over!\n");
                break;
            }

            // Check if the game is a draw
            if (checkDraw()) {
                printf("Game Over!\n");
                break;
            }

            // Switch to the other player's turn
            currentPlayer = 1 - currentPlayer;
        }

        // Print the current board after the move
        printf("Updated Board:\n");
        printBoard();
    }

    return 0;
}