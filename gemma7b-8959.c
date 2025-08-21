//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TURNS 10

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the game state
    int turn = 0;
    int board[MAX_TURNS] = {0};
    char player_symbol = 'X';

    // Play the game until the maximum number of turns is reached
    while (turn < MAX_TURNS)
    {
        // Get the player's move
        int move = rand() % MAX_TURNS;

        // If the move is valid, make it
        if (board[move] == 0)
        {
            board[move] = player_symbol;
            turn++;
        }
    }

    // Print the game board
    for (int i = 0; i < MAX_TURNS; i++)
    {
        printf("%c ", board[i]);
    }

    // Print the winner or draw
    if (board[0] == player_symbol)
    {
        printf("Player %c won!", player_symbol);
    }
    else if (board[MAX_TURNS - 1] == player_symbol)
    {
        printf("Player %c won!", player_symbol);
    }
    else
    {
        printf("It's a draw!");
    }

    return 0;
}