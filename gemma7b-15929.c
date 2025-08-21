//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: sophisticated
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT -1

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                              {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                              {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

    int player = 1;
    int move_made = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Play until someone wins or there is a draw
    while (!move_made)
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_x][move_y] == EMPTY_SPOT)
        {
            // Make the move
            board[move_x][move_y] = player;

            // Check if the player has won
            if (check_win(board, player))
            {
                move_made = 1;
                printf("Player %d has won!", player);
            }
            else
            {
                // Move made, but no win, so it's the next player's turn
                player = (player == 1) ? 2 : 1;
            }
        }
    }

    // If there is no winner, it's a draw
    if (!move_made)
    {
        printf("It's a draw!");
    }

    return 0;
}

int check_win(int **board, int player)
{
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
        {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[j][0] == player && board[j][1] == player && board[j][2] == player)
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