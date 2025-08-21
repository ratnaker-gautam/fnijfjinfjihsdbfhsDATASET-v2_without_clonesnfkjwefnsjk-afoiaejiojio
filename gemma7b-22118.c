//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int x, y, z, choice, score = 0;
    char board[10][10] = {{0}};

    // Create the game board
    for (x = 0; x < 10; x++)
    {
        for (y = 0; y < 10; y++)
        {
            board[x][y] = '-';
        }
    }

    // Place the initial piece
    board[5][5] = 'o';

    // Game loop
    while (score < 5)
    {
        // Display the board
        for (x = 0; x < 10; x++)
        {
            for (y = 0; y < 10; y++)
            {
                printf("%c ", board[x][y]);
            }
            printf("\n");
        }

        // Get the player's move
        printf("Enter your move (x, y): ");
        scanf("%d %d", &x, &y);

        // Validate the move
        if (x < 0 || x >= 10 || y < 0 || y >= 10)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Check if the move is valid
        if (board[x][y] != '-')
        {
            printf("Invalid move.\n");
            continue;
        }

        // Place the piece
        board[x][y] = 'o';

        // Check if the player has won
        if (board[x][y] == 'o' && board[x][y-1] == 'o' && board[x][y+1] == 'o' && board[x-1][y] == 'o' && board[x+1][y] == 'o')
        {
            score++;
            printf("You have won!\n");
        }
    }

    // Game over
    printf("Game over.\n");

    return 0;
}