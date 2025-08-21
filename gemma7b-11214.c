//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int board[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};

int main()
{
    int player = 1;
    int move = 0;
    int winner = 0;

    // Seed random number generator
    srand(time(NULL));

    // Loop until there is a winner or the board is full
    while (!winner && move < 9)
    {
        // Get the player's move
        move = rand() % 9;

        // If the move is valid, make the move
        if (board[move / 3][move % 3] == 0)
        {
            board[move / 3][move % 3] = player;
            move++;
        }

        // Check if the player has won
        winner = check_winner(player);

        // If the player has won, end the game
        if (winner)
        {
            printf("Player %d has won!", player);
        }

        // If the board is full, end the game
        if (move == 9)
        {
            printf("It's a draw!");
        }
    }

    return 0;
}

int check_winner(int player)
{
    // Check rows
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] && board[i][0] == board[i][2] && board[i][0] == player)
        {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++)
    {
        if (board[0][j] == board[1][j] && board[0][j] == board[2][j] && board[0][j] == player)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == player)
    {
        return 1;
    }

    // If there has not been a winner, return 0
    return 0;
}