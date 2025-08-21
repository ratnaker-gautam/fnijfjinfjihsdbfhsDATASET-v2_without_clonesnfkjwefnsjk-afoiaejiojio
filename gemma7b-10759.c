//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

int main()
{
    int x = 0, y = 0, direction = 1, speed = 1;
    char board[MAX_WIDTH][MAX_HEIGHT] = {{0}};

    // Initialize the board
    for (int i = 0; i < MAX_WIDTH; i++)
    {
        for (int j = 0; j < MAX_HEIGHT; j++)
        {
            board[i][j] = ' ';
        }
    }

    // Draw the invader
    board[x][y] = 'I';

    // Game loop
    while (!board[x][y] || direction == 1)
    {
        // Move the invader
        x += direction * speed;

        // Check if the invader has reached the edge of the board
        if (x < 0 || x >= MAX_WIDTH)
        {
            direction *= -1;
        }

        // Update the board
        board[x][y] = 'I';

        // Display the board
        for (int i = 0; i < MAX_WIDTH; i++)
        {
            for (int j = 0; j < MAX_HEIGHT; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Sleep
        sleep(1);
    }

    // Game over
    printf("Game over!");

    return 0;
}