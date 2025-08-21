//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: shape shifting
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int main()
{
    int board[3][3] = {{0, 0, 0},
                           {0, 0, 0},
                           {0, 0, 0}};
    int player = 1;
    int move = 0;
    char symbol = 'X';

    // Seed the random number generator
    srand(time(NULL));

    // Loop until the game is over
    while (!board[1][1] && move < 9)
    {
        // Get the move of the player
        move = rand() % 9;

        // If the move is valid, make it
        if (board[move / 3][move % 3] == 0)
        {
            board[move / 3][move % 3] = player;
            symbol = (player == 1) ? 'X' : 'O';
            player = (player == 1) ? 2 : 1;
        }
    }

    // Print the board
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }

    // Print the winner or draw
    if (board[1][1] == player)
    {
        printf("Player %d won!", player);
    }
    else if (move == 9)
    {
        printf("It's a draw!");
    }
    else
    {
        printf("Error!");
    }

    return 0;
}