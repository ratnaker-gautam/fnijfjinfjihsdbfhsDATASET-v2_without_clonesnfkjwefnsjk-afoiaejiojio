//Gemma-7B DATASET v1.0 Category: Table Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYER 2
#define BOARD_SIZE 5

int main()
{
    int player_num = MAX_PLAYER;
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0}};

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (player_num > 0)
    {
        // Get the player's move
        int move = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move][move] == 0)
        {
            // Place the player's piece on the board
            board[move][move] = player_num;

            // Check if the player has won
            if (check_win(board, player_num))
            {
                // Player has won
                printf("Player %d has won!\n", player_num);

                // End the game
                player_num = 0;
            }
            else
            {
                // Move the next player
                player_num = (player_num == 1) ? 2 : 1;
            }
        }
    }

    return 0;
}

int check_win(int board[BOARD_SIZE][BOARD_SIZE], int player_num)
{
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == board[1][i] == board[2][i] == board[3][i] == board[4][i] == player_num)
        {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[j][0] == board[j][1] == board[j][2] == board[j][3] == board[j][4] == player_num)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] == board[2][2] == board[3][3] == board[4][4] == player_num)
    {
        return 1;
    }

    // Check anti-diagonals
    if (board[0][4] == board[1][3] == board[2][2] == board[3][1] == board[4][0] == player_num)
    {
        return 1;
    }

    // No win
    return 0;
}