//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {0};
    int x, y, i, j, numPlayers = 2, player1 = 0, player2 = 1;
    char turn = 'A';

    // Initialize the board
    for (i = 0; i < MAX_SIZE; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Play the game
    while (!board[MAX_SIZE - 1][MAX_SIZE - 1])
    {
        // Get the player's move
        printf("Player %c, enter your move (x, y): ", turn);
        scanf("%d %d", &x, &y);

        // Validate the move
        if (x < 0 || x >= MAX_SIZE || y < 0 || y >= MAX_SIZE)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Place the bead
        board[x][y] = player1;

        // Percolation check
        if (board[x][y] == player1)
        {
            // Check horizontally
            for (i = x - 1; i >= 0 && board[i][y] == player1; i--)
            {
                board[i][y] = player1;
            }

            // Check vertically
            for (j = y - 1; j >= 0 && board[x][j] == player1; j--)
            {
                board[x][j] = player1;
            }
        }

        // Switch turns
        turn = (turn == 'A') ? 'B' : 'A';
        player1++;
        player2++;
    }

    // Print the winner
    printf("Winner: Player %c!\n", turn);

    return 0;
}