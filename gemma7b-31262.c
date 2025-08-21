//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

int main()
{
    int x, y, score = 0, direction = 1;
    char board[MAX_WIDTH * MAX_HEIGHT];

    // Initialize the board
    for (x = 0; x < MAX_WIDTH * MAX_HEIGHT; x++)
    {
        board[x] = ' ';
    }

    // Place the invaders
    board[5] = board[10] = board[15] = 'I';

    // Game loop
    while (!board[MAX_WIDTH * MAX_HEIGHT - 1])
    {
        // Move the invaders
        switch (direction)
        {
            case 1:
                for (x = 0; x < MAX_WIDTH; x++)
                {
                    board[x] = board[x + 1];
                }
                board[MAX_WIDTH - 1] = 'I';
                break;
            case -1:
                for (x = MAX_WIDTH - 1; x >= 0; x--)
                {
                    board[x] = board[x - 1];
                }
                board[0] = 'I';
                break;
        }

        // Check if the invaders have reached the end
        if (board[MAX_WIDTH * MAX_HEIGHT - 1] == 'I')
        {
            // Game over
            printf("Game over! Your score is: %d", score);
            break;
        }

        // Draw the board
        for (y = 0; y < MAX_HEIGHT; y++)
        {
            for (x = 0; x < MAX_WIDTH; x++)
            {
                printf("%c ", board[x + MAX_WIDTH * y]);
            }
            printf("\n");
        }

        // Increment the score
        score++;

        // Pause the game
        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}