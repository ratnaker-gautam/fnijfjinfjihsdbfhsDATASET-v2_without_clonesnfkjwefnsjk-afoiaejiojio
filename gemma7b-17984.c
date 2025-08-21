//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 50
#define HEIGHT 20

#define PLAYER_WIDTH 5
#define PLAYER_HEIGHT 3

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 2

int main()
{
    int x, y, score = 0, direction = 1, bulletX = WIDTH / 2, bulletY = HEIGHT - 1;

    char board[HEIGHT][WIDTH] = {{0}};

    // Draw the border
    for (x = 0; x < WIDTH; x++)
    {
        board[0][x] = '-';
        board[HEIGHT - 1][x] = '-';
    }

    for (y = 0; y < HEIGHT; y++)
    {
        board[y][0] = '|';
        board[y][WIDTH - 1] = '|';
    }

    // Place the player
    board[HEIGHT - 1][WIDTH / 2] = 'P';

    // Draw the bullets
    board[bulletY][bulletX] = 'B';

    // Game loop
    while (!board[bulletY][bulletX] && direction)
    {
        // Move the bullet
        bulletX += direction * 2;

        // Check if the bullet has reached the edge of the screen
        if (bulletX < 0 || bulletX >= WIDTH)
        {
            direction = -direction;
        }

        // Move the bullet down
        bulletY--;

        // Draw the board
        for (y = 0; y < HEIGHT; y++)
        {
            for (x = 0; x < WIDTH; x++)
            {
                printf("%c ", board[y][x]);
            }

            printf("\n");
        }

        // Update the score
        score++;

        // Sleep
        sleep(0.1);
    }

    // Game over
    printf("Game over! Your score is: %d", score);

    return 0;
}