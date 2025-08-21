//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 5
#define MAX_HEIGHT 5

int main()
{
    // Initialize the game board
    int board[MAX_WIDTH][MAX_HEIGHT] = {{0, 0, 0, 0, 0},
                              {0, 1, 1, 1, 0},
                              {0, 0, 1, 0, 0},
                              {0, 0, 0, 1, 0},
                              {0, 0, 0, 0, 0}};

    // Place the paddle
    board[2][MAX_HEIGHT - 1] = 1;

    // Game loop
    while (1)
    {

        // Print the game board
        for (int y = 0; y < MAX_HEIGHT; y++)
        {
            for (int x = 0; x < MAX_WIDTH; x++)
            {
                printf("%d ", board[x][y]);
            }
            printf("\n");
        }

        // Get the user's input
        int input = getchar();

        // Move the paddle
        switch (input)
        {
            case 'w':
                if (board[2][MAX_HEIGHT - 2] == 0)
                {
                    board[2][MAX_HEIGHT - 2] = 1;
                }
                break;
            case 's':
                if (board[2][MAX_HEIGHT - 3] == 0)
                {
                    board[2][MAX_HEIGHT - 3] = 1;
                }
                break;
        }

        // Check if the player has won or lost
        if (board[MAX_WIDTH - 1][MAX_HEIGHT - 1] == 1)
        {
            printf("You won!");
            break;
        }
        else if (board[0][MAX_HEIGHT - 1] == 1)
        {
            printf("You lost!");
            break;
        }
    }

    return 0;
}