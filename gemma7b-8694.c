//Gemma-7B DATASET v1.0 Category: Table Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int num_players = 2;
    char board[6][6] = {
        {'S', 'O', 'X', 'O', 'S', 'O'},
        {'O', 'X', 'S', 'O', 'X', 'O'},
        {'O', 'S', 'X', 'O', 'S', 'O'},
        {'X', 'O', 'S', 'X', 'O', 'S'},
        {'O', 'S', 'X', 'O', 'S', 'O'},
        {'O', 'X', 'S', 'O', 'X', 'O'}
    };

    // Game Loop
    while (!board[2][2] && board[0][0] != 'X')
    {
        // Get the player's move
        int row = rand() % 5;
        int col = rand() % 5;

        // Check if the move is valid
        if (board[row][col] == 'S' || board[row][col] == 'X')
        {
            continue;
        }

        // Make the move
        board[row][col] = 'X';

        // Check if the player has won
        if (board[row][col] == 'X')
        {
            printf("Player %d has won!\n", num_players);
            break;
        }

        // Next player's turn
        num_players++;
    }

    // Game Over
    if (board[2][2] == 'S')
    {
        printf("It's a draw!\n");
    }

    return 0;
}