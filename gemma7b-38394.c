//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int x, y, z, score = 0;
    char board[10][10] = { { 0 } };

    // Draw the initial board
    for (x = 0; x < 10; x++)
    {
        for (y = 0; y < 10; y++)
        {
            printf("%c ", board[x][y] ? board[x][y] : '.');
        }
        printf("\n");
    }

    // Game loop
    while (1)
    {
        // Get the player's move
        printf("Enter your move (x, y): ");
        scanf("%d %d", &x, &y);

        // Check if the move is valid
        if (x < 0 || x >= 10 || y < 0 || y >= 10)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Check if the move is occupied
        if (board[x][y] != 0)
        {
            printf("Move already taken.\n");
            continue;
        }

        // Place the player's mark on the board
        board[x][y] = 'X';

        // Draw the updated board
        for (x = 0; x < 10; x++)
        {
            for (y = 0; y < 10; y++)
            {
                printf("%c ", board[x][y] ? board[x][y] : '.');
            }
            printf("\n");
        }

        // Check if the player has won
        if (checkWin(board, x, y))
        {
            printf("You have won!\n");
            break;
        }

        // Check if the board is full
        if (isFull(board))
        {
            printf("It's a draw.\n");
            break;
        }

        // Increment the player's score
        score++;
    }

    // Final score
    printf("Your final score: %d\n", score);
}

int checkWin(char **board, int x, int y)
{
    // Check rows
    for (int i = 0; i < 10; i++)
    {
        if (board[x][i] == board[x][y] && board[x][i] != 0)
        {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < 10; j++)
    {
        if (board[j][y] == board[x][y] && board[j][y] != 0)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[x - 1][y - 1] == board[x][y] && board[x - 1][y - 1] != 0)
    {
        return 1;
    }

    // Check for draw
    if (isFull(board))
    {
        return 0;
    }

    // No win or draw
    return 0;
}

int isFull(char **board)
{
    for (int x = 0; x < 10; x++)
    {
        for (int y = 0; y < 10; y++)
        {
            if (board[x][y] == 0)
            {
                return 0;
            }
        }
    }

    // The board is full
    return 1;
}