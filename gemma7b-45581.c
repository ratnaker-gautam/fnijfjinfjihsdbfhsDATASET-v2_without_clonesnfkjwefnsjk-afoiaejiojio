//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: active
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int main()
{
    int board[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int player = 1;
    int move = 0;
    char symbol = 'X';

    // Seed the random number generator
    srand(time(NULL));

    // Loop until the game is over
    while (!board[0] && !board[1] && !board[2] && !board[3] && !board[4] && !board[5] && !board[6] && !board[7] && !board[8])
    {
        // Get the move of the AI
        move = getRandomMove(board);

        // Place the move of the AI
        board[move] = player;

        // Switch the player
        player *= -1;
    }

    // Check if the AI won
    if (board[0] == board[1] && board[0] == board[2] ||
        board[3] == board[4] && board[3] == board[5] ||
        board[6] == board[7] && board[6] == board[8] ||
        board[0] == board[3] && board[0] == board[6] ||
        board[1] == board[4] && board[1] == board[7] ||
        board[2] == board[5] && board[2] == board[8] ||
        board[0] == board[4] && board[0] == board[8] ||
        board[2] == board[4] && board[2] == board[6])
    {
        printf("The AI won!");
    }
    else
    {
        printf("It's a draw!");
    }

    return 0;
}

int getRandomMove(int board[])
{
    int move = rand() % 9;

    // If the move is already taken, get a new move
    while (board[move] != 0)
    {
        move = rand() % 9;
    }

    return move;
}