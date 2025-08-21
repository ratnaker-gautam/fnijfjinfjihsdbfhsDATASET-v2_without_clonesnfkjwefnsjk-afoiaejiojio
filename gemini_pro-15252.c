//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 10
#define BALL_RADIUS 1

#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77

int main()
{
    // Initialize the game state
    int paddle_x = WIDTH / 2;
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int ball_dx = 1;
    int ball_dy = 1;
    int score = 0;

    // Initialize the screen
    char screen[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            screen[i][j] = ' ';
        }
    }

    // Initialize the random number generator
    srand(time(NULL));

    // Game loop
    while (1)
    {
        // Clear the screen
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                screen[i][j] = ' ';
            }
        }

        // Draw the paddle
        for (int i = 0; i < PADDLE_WIDTH; i++)
        {
            screen[HEIGHT - 1][paddle_x + i] = '=';
        }

        // Draw the ball
        screen[ball_y][ball_x] = 'o';

        // Update the ball position
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Check for collisions with the walls
        if (ball_x < 0 || ball_x >= WIDTH)
        {
            ball_dx *= -1;
        }
        if (ball_y < 0)
        {
            ball_dy *= -1;
        }
        if (ball_y >= HEIGHT)
        {
            // The player lost the game
            break;
        }

        // Check for collisions with the paddle
        if (ball_y == HEIGHT - 1 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH)
        {
            ball_dy *= -1;
            score++;
        }

        // Display the screen
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                printf("%c", screen[i][j]);
            }
            printf("\n");
        }

        // Get the player input
        char input = getchar();
        switch (input)
        {
        case LEFT:
            paddle_x--;
            break;
        case RIGHT:
            paddle_x++;
            break;
        }

        // Clamp the paddle position
        paddle_x = fmax(0, fmin(paddle_x, WIDTH - PADDLE_WIDTH));
    }

    // Game over
    printf("Game over! Your score was %d\n", score);
    return 0;
}