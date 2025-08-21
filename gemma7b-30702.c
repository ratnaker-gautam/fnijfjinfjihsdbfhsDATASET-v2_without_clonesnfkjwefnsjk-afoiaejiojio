//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define BALL_SIZE 5
#define PADDLE_SIZE 10

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the game variables
    int x = WIDTH / 2;
    int y = HEIGHT / 2;
    int dx = rand() % 3 - 1;
    int dy = rand() % 3 - 1;
    int score = 0;
    int opponent_score = 0;
    int game_over = 0;

    // Initialize the paddles
    int paddle_x1 = WIDTH / 4;
    int paddle_y1 = HEIGHT - PADDLE_SIZE;
    int paddle_x2 = WIDTH * 3 / 4;
    int paddle_y2 = HEIGHT - PADDLE_SIZE;

    // Game loop
    while (!game_over)
    {
        // Move the ball
        x += dx * 0.1;
        y += dy * 0.1;

        // Check if the ball has hit a paddle
        if (x + BALL_SIZE / 2 >= paddle_x1 && y <= paddle_y1)
        {
            dx *= -1;
        }
        if (x - BALL_SIZE / 2 <= paddle_x2 && y <= paddle_y2)
        {
            dx *= -1;
        }

        // Check if the ball has hit the wall
        if (x >= WIDTH - BALL_SIZE / 2)
        {
            dx *= -1;
            score++;
        }
        if (x <= BALL_SIZE / 2)
        {
            dx *= -1;
            opponent_score++;
        }

        // Check if the ball has reached the top or bottom of the screen
        if (y <= 0)
        {
            dy *= -1;
        }
        if (y >= HEIGHT - BALL_SIZE)
        {
            dy *= -1;
        }

        // Update the paddle's position
        paddle_y1 = HEIGHT - PADDLE_SIZE - dy * 0.05;
        paddle_y2 = HEIGHT - PADDLE_SIZE - dy * 0.05;

        // Draw the game
        system("clear");
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                if (x >= j && x <= j + BALL_SIZE && y >= i && y <= i + BALL_SIZE)
                {
                    printf("o ");
                }
                else if (paddle_x1 >= j && paddle_x1 <= j + PADDLE_SIZE && paddle_y1 >= i && paddle_y1 <= i + PADDLE_SIZE)
                {
                    printf("P ");
                }
                else if (paddle_x2 >= j && paddle_x2 <= j + PADDLE_SIZE && paddle_y2 >= i && paddle_y2 <= i + PADDLE_SIZE)
                {
                    printf("p ");
                }
                else
                {
                    printf(". ");
                }
            }
            printf("\n");
        }

        // Print the scores
        printf("Score: %d\n", score);
        printf("Opponent's Score: %d\n", opponent_score);

        // Check if the game is over
        if (score >= 5 || opponent_score >= 5)
        {
            game_over = 1;
        }

        // Sleep for a bit
        sleep(0.05);
    }

    // Print the game over message
    system("clear");
    printf("Game Over!\n");
    printf("The winner is: ");
    if (score > opponent_score)
    {
        printf("You!");
    }
    else
    {
        printf("Opponent!");
    }

    return 0;
}