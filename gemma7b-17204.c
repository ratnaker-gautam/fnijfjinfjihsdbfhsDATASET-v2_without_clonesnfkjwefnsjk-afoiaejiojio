//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BALL_SPEED 5
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100

int main()
{
    // Initialize the random number generator
    srand(time(NULL));

    // Create the ball position and speed
    int ball_x = rand() % PADDLE_WIDTH;
    int ball_y = 0;
    int ball_speed_x = rand() % MAX_BALL_SPEED;
    int ball_speed_y = rand() % MAX_BALL_SPEED;

    // Create the paddle positions
    int paddle_1_x = 0;
    int paddle_1_y = 0;
    int paddle_2_x = PADDLE_WIDTH - 1;
    int paddle_2_y = PADDLE_HEIGHT - 1;

    // Game loop
    while (1)
    {
        // Display the game board
        system("clear");
        printf("   |   |\n");
        printf(" -| -| |\n");
        printf("   |   |\n");
        printf("   | P | |\n");
        printf("   |   |\n");
        printf("   | P | |\n");
        printf("   |   |\n");
        printf("-------------------\n");

        // Move the ball
        ball_x += ball_speed_x * 0.1;
        ball_y += ball_speed_y * 0.1;

        // Check if the ball has hit a paddle
        if (ball_x + ball_speed_x * 0.1 >= paddle_2_x || ball_x + ball_speed_x * 0.1 <= paddle_1_x)
        {
            ball_speed_x *= -1;
        }

        // Check if the ball has reached the edge of the screen
        if (ball_y >= paddle_2_y)
        {
            printf("Game Over!\n");
            break;
        }

        // Move the paddles
        if (ball_x < paddle_1_x)
        {
            paddle_1_x--;
        }
        else if (ball_x > paddle_2_x)
        {
            paddle_2_x++;
        }

        // Sleep for a while
        sleep(0.1);
    }

    return 0;
}