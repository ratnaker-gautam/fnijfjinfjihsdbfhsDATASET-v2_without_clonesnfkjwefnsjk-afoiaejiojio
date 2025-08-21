//Gemma-7B DATASET v1.0 Category: Table Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define PLAYER_X 1
#define PLAYER_O 2

int main()
{
    // Initialize the game board
    int board[BOARD_SIZE][BOARD_SIZE] = {0};

    // Seed the random number generator
    srand(time(NULL));

    // Determine the player who starts
    int player = rand() % 2 == 0 ? PLAYER_X : PLAYER_O;

    // Play the game
    while (!board[2][2] && !board[3][2] && !board[2][3])
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_x][move_y] == 0)
        {
            // Make the move
            board[move_x][move_y] = player;

            // Print the move
            printf("Player %d made a move at (%d, %d).\n", player, move_x, move_y);
        }
    }

    // Check if the game has been won
    if (board[2][2] == player || board[3][2] == player || board[2][3] == player)
    {
        // Print the winner
        printf("Player %d won the game!\n", player);
    }
    else
    {
        // Print a draw
        printf("It's a draw.\n");
    }

    return 0;
}