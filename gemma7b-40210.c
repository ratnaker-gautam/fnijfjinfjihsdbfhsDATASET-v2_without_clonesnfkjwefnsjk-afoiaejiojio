//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

#define BALL_SIZE 10
#define PADDLE_SIZE 100

int main()
{
    int x, y, ball_x, ball_y, paddle_x, paddle_y, direction, score_a = 0, score_b = 0;
    char key;

    // Initialize the random number generator
    srand(time(NULL));

    // Create the game loop
    while (score_a < 5 && score_b < 5)
    {
        // Clear the screen
        system("clear");

        // Draw the border
        for (x = 0; x < WIDTH; x++)
        {
            for (y = 0; y < HEIGHT; y++)
            {
                if (x == 0 || x == WIDTH - 1)
                {
                    printf("#");
                }
                else if (y == 0)
                {
                    printf("%c", 219);
                }
                else
                {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Draw the paddle and ball
        printf("o");
        for (x = paddle_x; x < paddle_x + PADDLE_SIZE; x++)
        {
            printf("%c", 247);
        }
        printf("\n");
        printf("o");
        for (x = ball_x; x < ball_x + BALL_SIZE; x++)
        {
            printf("%c", 242);
        }
        printf("\n");

        // Get the direction of the ball
        direction = rand() % 2;

        // Move the ball
        ball_x += direction * 5;

        // Move the paddle
        if (key == 'w')
        {
            paddle_y--;
        }
        else if (key == 's')
        {
            paddle_y++;
        }

        // Check if the ball has hit the paddle
        if (ball_x + BALL_SIZE / 2 >= paddle_x && ball_x + BALL_SIZE / 2 <= paddle_x + PADDLE_SIZE && ball_y == paddle_y)
        {
            direction *= -1;
        }

        // Check if the ball has hit the border
        if (ball_x < 0 || ball_x >= WIDTH)
        {
            score_a++;
            direction *= -1;
        }
        if (ball_y < 0)
        {
            score_b++;
            direction *= -1;
        }

        // Get the key pressed
        key = getchar();
    }

    // Print the final score
    system("clear");
    printf("Game Over!\n");
    printf("Score: %d - %d", score_a, score_b);

    return 0;
}