//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    char board[9] = { '1', '2', '3', '4', '5', '6', '7', '8', '9' };
    int turn = 0;
    char winner = ' ';

    // Paranoia: Seed the random number generator with the current time.
    srand(time(NULL));

    // Loop until there is a winner or the board is full.
    while (winner == ' ' && board[0] != 'O' && board[1] != 'O' && board[2] != 'O' && board[3] != 'O' && board[4] != 'O' && board[5] != 'O' && board[6] != 'O' && board[7] != 'O' && board[8] != 'O')
    {
        // Get the move of the current player.
        int move = rand() % 9;

        // If the move is valid, make it.
        if (board[move] == ' ')
        {
            board[move] = turn == 0 ? 'X' : 'O';
            turn++;
        }
    }

    // Check if there is a winner.
    if (board[0] == board[1] && board[0] == board[2] || board[3] == board[4] && board[3] == board[5] || board[6] == board[7] && board[6] == board[8] || board[0] == board[3] && board[0] == board[6] || board[1] == board[4] && board[1] == board[7] || board[2] == board[5] && board[2] == board[8])
    {
        winner = board[0] == 'X' ? 'X' : 'O';
    }

    // Print the board.
    printf("   |---|---|---|\n");
    printf("  | %c | %c | %c | \n", board[0], board[1], board[2]);
    printf("  |---|---|---|\n");
    printf("  | %c | %c | %c | \n", board[3], board[4], board[5]);
    printf("  |---|---|---|\n");
    printf("  | %c | %c | %c | \n", board[6], board[7], board[8]);
    printf("   |---|---|---|\n");

    // Print the winner.
    if (winner != ' ')
    {
        printf("The winner is: %c!\n", winner);
    }
    else
    {
        printf("It's a draw!\n");
    }

    return 0;
}