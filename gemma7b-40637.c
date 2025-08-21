//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i, j, x, y, z, score = 0, board[10][10] = {{0}};

    printf("Welcome to the Mathematical Game!\n");
    printf("-----------------------\n");

    // Initialize the game board
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            board[i][j] = 0;
        }
    }

    // Get the number of players
    printf("Enter the number of players (2-4): ");
    scanf("%d", &n);

    // Place the players' pieces
    for (i = 0; i < n; i++)
    {
        printf("Enter the coordinates of player %d's piece (x, y): ", i + 1);
        scanf("%d %d", &x, &y);

        board[x][y] = i + 1;
    }

    // Determine the winner
    while (score == 0)
    {
        // Check if the player has won
        for (i = 0; i < 10; i++)
        {
            for (j = 0; j < 10; j++)
            {
                if (board[i][j] == 1 && (board[i][j - 1] == 1 || board[i][j + 1] == 1 || board[i - 1][j] == 1 || board[i + 1][j] == 1))
                {
                    score = 1;
                    break;
                }
            }
        }

        // If no winner, move to the next turn
        printf("Enter the coordinates of the next move (x, y): ");
        scanf("%d %d", &x, &y);

        // Place the player's piece
        board[x][y] = board[x][y] + 1;
    }

    // Print the winner
    printf("The winner is player %d!", board[x][y]);

    return 0;
}