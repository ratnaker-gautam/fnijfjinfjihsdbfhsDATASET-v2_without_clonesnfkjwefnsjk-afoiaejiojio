//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: systematic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_CELL -1
#define PLAYER_X 1
#define PLAYER_O 2

int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_CELL, EMPTY_CELL, EMPTY_CELL},
                              {EMPTY_CELL, EMPTY_CELL, EMPTY_CELL},
                              {EMPTY_CELL, EMPTY_CELL, EMPTY_CELL}};

int main()
{
    int player = PLAYER_X;
    int game_state = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Play the game until someone wins or it's a draw
    while (game_state == 0)
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_x][move_y] != EMPTY_CELL)
        {
            continue;
        }

        // Make the move
        board[move_x][move_y] = player;

        // Check if the player has won
        game_state = check_win(player);

        // If the player has not won, switch to the next player
        if (game_state == 0)
        {
            player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }
    }

    // Print the winner or draw message
    if (game_state == PLAYER_X)
    {
        printf("Player X has won!");
    }
    else if (game_state == PLAYER_O)
    {
        printf("Player O has won!");
    }
    else
    {
        printf("It's a draw!");
    }

    return 0;
}

int check_win(int player)
{
    // Check the rows
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] == player)
        {
            return player;
        }
    }

    // Check the columns
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] == player)
        {
            return player;
        }
    }

    // Check the diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == player)
    {
        return player;
    }

    // If there has not been a win, return 0
    return 0;
}