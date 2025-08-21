//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    char board[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    char player = 'X';
    char computerMove = 'O';
    int moveMade = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Computer's first move
    computerMove = board[rand() % 9];

    // Loop until the game is over
    while (!moveMade)
    {
        // Get the player's move
        int move = rand() % 9;

        // If the move is valid, make the move
        if (board[move] == '1' && move != computerMove)
        {
            board[move] = player;
            moveMade = 1;
        }
    }

    // Print the board
    for (int i = 0; i < 9; i++)
    {
        printf("%c ", board[i]);
    }

    // Check if the player won or lost
    if (board[0] == player || board[1] == player || board[2] == player ||
        board[3] == player || board[4] == player || board[5] == player ||
        board[6] == player || board[7] == player || board[8] == player)
    {
        printf("You won!");
    }
    else
    {
        printf("You lost!");
    }

    return 0;
}