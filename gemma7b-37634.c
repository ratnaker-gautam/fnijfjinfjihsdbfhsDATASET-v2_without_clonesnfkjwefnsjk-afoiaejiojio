//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_CELL -1
#define PLAYER_X 0
#define PLAYER_O 1

int main()
{
    // Initialize the game board
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_CELL, EMPTY_CELL, EMPTY_CELL},
                                {EMPTY_CELL, EMPTY_CELL, EMPTY_CELL},
                                {EMPTY_CELL, EMPTY_CELL, EMPTY_CELL}};

    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    int game_state = 0;
    while (game_state == 0)
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_x][move_y] == EMPTY_CELL)
        {
            // Make the move
            board[move_x][move_y] = PLAYER_X;

            // Check if the player has won
            game_state = check_win(board, PLAYER_X);

            // If the player has not won, switch to the next player
            if (game_state == 0)
            {
                board[move_x][move_y] = PLAYER_O;
            }
        }
    }

    // Print the winner or draw
    if (game_state == PLAYER_X)
    {
        printf("Player X won!\n");
    }
    else if (game_state == PLAYER_O)
    {
        printf("Player O won!\n");
    }
    else
    {
        printf("It's a draw!\n");
    }

    return 0;
}

int check_win(int **board, int player)
{
    // Check the rows
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
        {
            return player;
        }
    }

    // Check the columns
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[j][0] == player && board[j][1] == player && board[j][2] == player)
        {
            return player;
        }
    }

    // Check the diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        return player;
    }
    else if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
    {
        return player;
    }

    // If there has not been a win, return 0
    return 0;
}