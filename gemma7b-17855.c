//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

int main()
{
    int x, y, score = 0, enemy_x = 0, enemy_y = 0, direction = 1;
    char board[MAX_WIDTH * MAX_HEIGHT];

    // Initialize the board
    for (x = 0; x < MAX_WIDTH * MAX_HEIGHT; x++)
    {
        board[x] = ' ';
    }

    // Draw the initial enemy position
    board[enemy_x * MAX_HEIGHT + enemy_y] = 'E';

    // Game loop
    while (!board[MAX_WIDTH * MAX_HEIGHT - 1])
    {
        // Move the enemy
        enemy_x += direction;

        // Check if the enemy has reached the edge of the board
        if (enemy_x == 0 || enemy_x == MAX_WIDTH - 1)
        {
            direction *= -1;
        }

        // Update the enemy position
        board[enemy_x * MAX_HEIGHT + enemy_y] = 'E';

        // Draw the board
        for (y = 0; y < MAX_HEIGHT; y++)
        {
            for (x = 0; x < MAX_WIDTH; x++)
            {
                printf("%c ", board[x * MAX_HEIGHT + y]);
            }

            printf("\n");
        }

        // Check if the player has lost
        if (board[MAX_WIDTH * MAX_HEIGHT - 1] == 'H')
        {
            printf("Game over! Your score is: %d", score);
            break;
        }

        // Increment the score
        score++;
    }

    return 0;
}