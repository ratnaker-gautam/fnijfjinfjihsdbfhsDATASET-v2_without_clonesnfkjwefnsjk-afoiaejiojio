//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 5
#define HEIGHT 5
#define BALL_SIZE 20

int main()
{
    int x = 0, y = 0, ball_x = WIDTH / 2, ball_y = HEIGHT / 2, direction = 1, score = 0;
    char board[HEIGHT][WIDTH] = {{0}};

    // Initialize the board
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            board[i][j] = '#';
        }
    }

    // Draw the border
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            if (i == 0 || j == 0 || i == HEIGHT - 1 || j == WIDTH - 1)
            {
                board[i][j] = '*';
            }
        }
    }

    // Place the ball
    board[ball_y][ball_x] = 'O';

    // Game loop
    while (!board[ball_y][ball_x] && direction)
    {
        // Move the ball
        ball_x += direction * 2;
        ball_y--;

        // Check if the ball has hit a wall
        if (ball_x < 0 || ball_x >= WIDTH)
        {
            direction *= -1;
        }

        // Check if the ball has hit the border
        if (ball_y < 0)
        {
            direction = 0;
            score++;
        }

        // Draw the board
        system("clear");
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Display the score
        printf("Score: %d", score);
        printf("\n");

        // Sleep
        sleep(1);
    }

    // Game over
    system("clear");
    printf("Game over!");
    printf("\n");
    printf("Your score: %d", score);

    return 0;
}