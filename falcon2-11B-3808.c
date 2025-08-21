//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print the board
void print_board(int board[3][3]) {
    printf("\n");
    printf("---------");
    printf("| %d | %d | %d |\n", board[0][0], board[0][1], board[0][2]);
    printf("---------");
    printf("| %d | %d | %d |\n", board[1][0], board[1][1], board[1][2]);
    printf("---------");
    printf("| %d | %d | %d |\n", board[2][0], board[2][1], board[2][2]);
    printf("\n");
}

// Function to check if the game is over
int game_over(int board[3][3]) {
    // Check if there is a winner
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1; // Player 1 wins
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1; // Player 1 wins
        }
        if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
            return 1; // Player 1 wins
        }
    }

    // Check if the game is a tie
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == -1 && board[i][1] == -1 && board[i][2] == -1) {
            return 0; // Tie
        }
    }
    return -1; // Game is not over
}

// Function to play the game
void play_game() {
    srand(time(NULL)); // Seed the random number generator
    int board[3][3] = { { -1, -1, -1 }, { -1, -1, -1 }, { -1, -1, -1 } };
    int player = 0;
    int move = 1;
    int turn = 0;

    while (game_over(board) == -1) {
        if (turn % 2 == 0) {
            printf("Player 1's turn (X):\n");
        } else {
            printf("Player 2's turn (O):\n");
        }

        // Get the move from the player
        printf("Enter the row (1-3): ");
        scanf("%d", &board[move][0]);
        printf("Enter the column (1-3): ");
        scanf("%d", &board[move][1]);

        // Update the board
        board[move][2] = -1; // Mark the move as empty
        if (turn % 2 == 0) {
            board[move][0] = 1; // Player 1's move
        } else {
            board[move][0] = 2; // Player 2's move
        }
        move++;
        turn++;

        // Print the board after the move
        print_board(board);

        // Check if the game is over
        if (game_over(board)!= -1) {
            printf("\n");
            printf("Game over! ");
            printf("Player %d wins!\n", board[0][0]);
            break;
        }
    }
}

// Main function
int main() {
    play_game();
    return 0;
}