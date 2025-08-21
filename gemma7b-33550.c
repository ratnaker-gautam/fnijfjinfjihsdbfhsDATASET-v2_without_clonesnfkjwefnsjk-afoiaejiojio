//Gemma-7B DATASET v1.0 Category: Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, m, i, j, score = 0, highScore = 0;
    char board[10][10] = {{0}};

    // Initialize the game board
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            board[i][j] = ' ';
        }
    }

    // Get the number of players
    printf("Enter the number of players (2-4): ");
    scanf("%d", &n);

    // Create the game loop
    while (score < n)
    {
        // Get the player's move
        printf("Enter your move (e.g. 0-9, 0-9): ");
        scanf("%d %d", &i, &j);

        // Check if the move is valid
        if (board[i][j] == ' ' && i >= 0 && i < 10 && j >= 0 && j < 10)
        {
            // Place the player's piece on the board
            board[i][j] = 'X';

            // Check if the player has won
            if (checkWin(board, i, j) == 1)
            {
                score++;
                printf("You have won!");
            }
            else
            {
                // Update the high score if necessary
                if (score > highScore)
                {
                    highScore = score;
                }

                // Continue the game
                continue;
            }
        }
        else
        {
            printf("Invalid move. Please try again.");
        }
    }

    // End the game
    printf("Game over. The high score is: %d", highScore);

    return 0;
}

int checkWin(char board[][10], int i, int j)
{
    // Check the rows
    for (int r = 0; r < 10; r++)
    {
        if (board[r][i] == board[r][j] && board[r][i] == 'X')
        {
            return 1;
        }
    }

    // Check the columns
    for (int c = 0; c < 10; c++)
    {
        if (board[i][c] == board[j][c] && board[i][c] == 'X')
        {
            return 1;
        }
    }

    // Check the diagonals
    if (board[i][j] == board[i + 1][j - 1] && board[i][j] == 'X')
    {
        return 1;
    }

    // Check the other diagonal
    if (board[i][j] == board[i - 1][j + 1] && board[i][j] == 'X')
    {
        return 1;
    }

    // No winner
    return 0;
}