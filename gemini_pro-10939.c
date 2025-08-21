//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main()
{
    srand(time(NULL));

    int ballX = WIDTH / 2;
    int ballY = HEIGHT / 2;
    int ballVX = 1;
    int ballVY = 1;

    int paddleX = WIDTH / 2;
    int paddleW = 10;

    int bricks[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            bricks[i][j] = 1;
        }
    }

    while (1)
    {
        // Draw the game
        system("clear");
        printf("Score: %d\n", 0);
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                if (bricks[i][j] == 1)
                {
                    printf("#");
                }
                else
                {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("+");
        for (int i = 0; i < paddleW; i++)
        {
            printf("-");
        }
        printf("+\n");

        // Update the ball's position
        ballX += ballVX;
        ballY += ballVY;

        // Check if the ball hit a wall
        if (ballX <= 0 || ballX >= WIDTH)
        {
            ballVX *= -1;
        }
        if (ballY <= 0)
        {
            ballVY *= -1;
        }

        // Check if the ball hit the paddle
        if (ballY == HEIGHT - 1 && ballX >= paddleX && ballX < paddleX + paddleW)
        {
            ballVY *= -1;
        }

        // Check if the ball hit a brick
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                if (bricks[i][j] == 1 && ballX == j && ballY == i)
                {
                    bricks[i][j] = 0;
                    ballVY *= -1;
                }
            }
        }

        // Check if the game is over
        if (ballY >= HEIGHT)
        {
            printf("Game Over!\n");
            break;
        }

        // Check if the player has won
        int bricksLeft = 0;
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                if (bricks[i][j] == 1)
                {
                    bricksLeft++;
                }
            }
        }
        if (bricksLeft == 0)
        {
            printf("You win!\n");
            break;
        }

        // Get input from the player
        char input;
        scanf(" %c", &input);

        // Move the paddle
        if (input == 'a' && paddleX > 0)
        {
            paddleX--;
        }
        if (input == 'd' && paddleX < WIDTH - paddleW)
        {
            paddleX++;
        }

        // Sleep for a bit
        usleep(10000);
    }

    return 0;
}