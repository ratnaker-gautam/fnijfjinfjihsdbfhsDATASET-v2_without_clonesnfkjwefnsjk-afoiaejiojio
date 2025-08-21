//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

int main()
{
    int x = 0, y = 0, dx = 1, dy = 1, score = 0, game_over = 0;
    char board[MAX_WIDTH * MAX_HEIGHT];

    // Initialize the board
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++)
    {
        board[i] = ' ';
    }

    // Draw the initial alien
    board[x] = 'A';

    // Game loop
    while (!game_over)
    {
        // Move the alien
        x += dx;
        y += dy;

        // Check if the alien has reached the edge of the board
        if (x >= MAX_WIDTH - 1 || x <= 0)
        {
            dx *= -1;
        }

        if (y >= MAX_HEIGHT - 1)
        {
            game_over = 1;
        }

        // Draw the alien
        board[x] = 'A';

        // Display the board
        for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++)
        {
            printf("%c ", board[i]);
        }

        printf("\n");

        // Pause the game
        sleep(0.1);
    }

    // Game over message
    printf("Game over! Your score is: %d", score);

    return 0;
}