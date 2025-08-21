//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int board[MAX][MAX] = {{0}};
    int x, y, i, j, water_pos = 0, drop_water = 0, game_over = 0;

    system("clear");

    // Draw the initial board
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Simulate water flow
    while (!game_over)
    {
        printf("Enter the position of the drop of water (x, y): ");
        scanf("%d %d", &x, &y);

        // Check if the position is valid
        if (x < 0 || x >= MAX || y < 0 || y >= MAX)
        {
            printf("Invalid position!\n");
            continue;
        }

        // Place the drop of water
        board[x][y] = 1;

        // Spread the water
        for (i = x - 1; i <= x + 1; i++)
        {
            for (j = y - 1; j <= y + 1; j++)
            {
                // If the position is valid and the cell is empty, and the distance is less than 2
                if (board[i][j] == 0 && i >= 0 && i < MAX && j >= 0 && j < MAX && abs(i - x) + abs(j - y) <= 1)
                {
                    board[i][j] = 1;
                }
            }
        }

        // Draw the updated board
        for (i = 0; i < MAX; i++)
        {
            for (j = 0; j < MAX; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Check if the game is over
        for (i = 0; i < MAX; i++)
        {
            for (j = 0; j < MAX; j++)
            {
                if (board[i][j] == 0)
                {
                    game_over = 1;
                }
            }
        }

        // Increment the number of drops of water
        drop_water++;
    }

    // Game over message
    printf("Game over! You have placed %d drops of water.\n", drop_water);

    return 0;
}