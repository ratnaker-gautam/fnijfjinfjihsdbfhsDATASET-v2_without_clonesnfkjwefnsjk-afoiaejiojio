//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int board[MAX][MAX], i, j, k, l, r, s, game_over = 0;
    char c;

    // Initialize the board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            board[i][j] = 0;
        }
    }

    // Place the initial seeds
    board[2][3] = 1;
    board[3][2] = 1;
    board[4][2] = 1;
    board[5][2] = 1;
    board[5][3] = 1;

    // Game loop
    while (!game_over)
    {
        // Print the board
        for (i = 0; i < MAX; i++)
        {
            for (j = 0; j < MAX; j++)
            {
                printf("%c ", board[i][j] ? '*' : '.');
            }
            printf("\n");
        }

        // Check if the game is over
        game_over = check_game_over(board);

        // Get the player's move
        printf("Enter your move (x,y): ");
        scanf("%d %d", &k, &l);

        // Validate the move
        if (k < 0 || k >= MAX || l < 0 || l >= MAX)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Make the move
        board[k][l] = 1;

        // Check if the move was successful
        if (check_move(board, k, l) == 0)
        {
            printf("Invalid move.\n");
            continue;
        }
    }

    // Print the final board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%c ", board[i][j] ? '*' : '.');
        }
        printf("\n");
    }

    // Game over message
    printf("Game over!\n");

    return 0;
}

int check_game_over(int **board)
{
    // Check if the player has won
    for (int i = 0; i < MAX; i++)
    {
        if (board[0][i] == board[MAX - 1][i] && board[0][i] != 0)
        {
            return 1;
        }
    }

    // Check if the player has lost
    for (int j = 0; j < MAX; j++)
    {
        if (board[j][0] == board[j][MAX - 1] && board[j][0] != 0)
        {
            return 1;
        }
    }

    // If there are no winners or losers, the game is still on
    return 0;
}

int check_move(int **board, int x, int y)
{
    // Check if the move is valid
    if (board[x][y] != 0)
    {
        return 0;
    }

    // Check if the move would cause a win
    for (int i = x - 1; i <= x + 1; i++)
    {
        for (int j = y - 1; j <= y + 1; j++)
        {
            if (board[i][j] == 1)
            {
                return 0;
            }
        }
    }

    // If the move is valid, return 1
    return 1;
}