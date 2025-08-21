//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Claude Shannon
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPACE 0
#define PLAYER_X 1
#define PLAYER_O 2

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                              {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                              {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}};

    int player = PLAYER_X;
    int game_won = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Play until someone wins or there is a draw
    while (!game_won)
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // If the move is valid, make the move
        if (board[move_x][move_y] == EMPTY_SPACE)
        {
            board[move_x][move_y] = player;

            // Check if the player has won
            game_won = check_win(board, player);

            // If the player has not won, switch to the next player
            if (!game_won)
            {
                player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
            }
        }
    }

    // Print the winner or draw
    if (game_won)
    {
        printf("The winner is: %d\n", player);
    }
    else
    {
        printf("It's a draw\n");
    }

    return 0;
}

int check_win(int **board, int player)
{
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        if (board[r][0] == player && board[r][1] == player && board[r][2] == player)
        {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++)
    {
        if (board[0][c] == player && board[1][c] == player && board[2][c] == player)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        return 1;
    }
    else if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
    {
        return 1;
    }

    // No win, so return 0
    return 0;
}