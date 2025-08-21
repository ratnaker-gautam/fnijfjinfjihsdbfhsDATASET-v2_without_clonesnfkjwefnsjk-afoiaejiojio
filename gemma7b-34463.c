//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O 2

int main()
{
    // Initialize the game board
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                               {0, 0, 0},
                               {0, 0, 0}};

    // Seed the random number generator
    srand(time(NULL));

    // Determine the player who goes first
    int player_turn = rand() % 2 + 1;

    // Game loop
    while (!board[BOARD_SIZE - 1][BOARD_SIZE - 1])
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_x][move_y] == 0)
        {
            // Place the player's mark on the board
            board[move_x][move_y] = player_turn;

            // Switch turns
            player_turn = (player_turn == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }
    }

    // Check who won the game
    int winner = board[BOARD_SIZE - 1][BOARD_SIZE - 1];
    switch (winner)
    {
        case PLAYER_X:
            printf("Player X won!");
            break;
        case PLAYER_O:
            printf("Player O won!");
            break;
        default:
            printf("It's a draw!");
            break;
    }

    return 0;
}