//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

int main()
{
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int x, y;
    int generation = 0;

    // Initialize the board with some random live cells
    for (x = 0; x < MAX_SIZE; x++)
    {
        for (y = 0; y < MAX_SIZE; y++)
        {
            board[x][y] = rand() % 2;
        }
    }

    // Game of Life simulation loop
    while (1)
    {
        // Calculate the number of neighbors for each cell
        for (x = 0; x < MAX_SIZE; x++)
        {
            for (y = 0; y < MAX_SIZE; y++)
            {
                int neighbors = 0;
                // Check the four adjacent cells
                if (board[x - 1][y] == 1) neighbors++;
                if (board[x + 1][y] == 1) neighbors++;
                if (board[x][y - 1] == 1) neighbors++;
                if (board[x][y + 1] == 1) neighbors++;

                // Apply the Game of Life rules
                if (board[x][y] == 1 && neighbors < 2) board[x][y] = 0;
                if (board[x][y] == 0 && neighbors == 3) board[x][y] = 1;
            }
        }

        // Print the board
        for (x = 0; x < MAX_SIZE; x++)
        {
            for (y = 0; y < MAX_SIZE; y++)
            {
                printf("%d ", board[x][y]);
            }
            printf("\n");
        }

        // Increment the generation number
        generation++;

        // Check if the player wants to continue
        char continue_game;
        printf("Press 'c' to continue or any key to quit: ");
        scanf("%c", &continue_game);

        // Break out of the loop if the player does not want to continue
        if (continue_game != 'c') break;
    }

    return 0;
}