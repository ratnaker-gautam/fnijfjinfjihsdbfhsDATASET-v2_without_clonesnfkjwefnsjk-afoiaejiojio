//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int player = 1, turn = 0, win = 0;

    // Initialize the board
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    // Game loop
    while (!win && turn < 9)
    {
        // Get the player's move
        int row, column;
        printf("Enter row: ");
        scanf("%d", &row);
        printf("Enter column: ");
        scanf("%d", &column);

        // Validate the move
        if (board[row][column] != 0)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Place the piece on the board
        board[row][column] = player;

        // Check if the player has won
        win = checkWin(board, player);

        // Increment the turn
        turn++;
    }

    // Check if the game has ended
    if (win)
    {
        printf("Congratulations, %d, you have won!\n", player);
    }
    else
    {
        printf("It's a draw.\n");
    }

    return 0;
}

int checkWin(int **board, int player)
{
    // Check rows
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            if (board[i][j] == player && board[i][j] == board[i][j+1] && board[i][j] == board[i][j+2] && board[i][j] == board[i][j+3])
            {
                return 1;
            }
        }
    }

    // Check columns
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            if (board[j][i] == player && board[j][i] == board[j+1][i] && board[j][i] == board[j+2][i] && board[j][i] == board[j+3][i])
            {
                return 1;
            }
        }
    }

    // Check diagonals
    for (int i = 0; i < MAX_SIZE; i++)
    {
        for (int j = 0; j < MAX_SIZE; j++)
        {
            if (board[i][j] == player && board[i][j] == board[i+1][j+1] && board[i][j] == board[i+2][j+2] && board[i][j] == board[i+3][j+3])
            {
                return 1;
            }
        }
    }

    // No winner
    return 0;
}