//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Initialize random seed
    srand(time(NULL));

    // Game Variables
    int width = 10, height = 10, paddleWidth = 2, paddleHeight = 5, ballRadius = 3, ballX = 5, ballY = 5;
    int paddleX = width - paddleWidth - 1, paddleY = height - paddleHeight - 1;
    int ballXDir = 1, ballYDir = 1;
    int paddleScore = 0, ballScore = 0;

    // Display game window
    printf("Breakout Game Clone\n");

    // Game loop
    while (1)
    {
        // Clear screen
        system("clear");

        // Draw background
        printf("\n\n");
        for (int i = 0; i < height; i++)
        {
            printf("+");
        }
        printf("-\n");

        // Draw paddle
        printf("Paddle : %d %d\n", paddleX, paddleY);
        for (int i = 0; i < paddleHeight; i++)
        {
            printf("X");
        }
        printf("O\n");

        // Draw ball
        printf("Ball : %d %d\n", ballX, ballY);
        for (int i = 0; i < ballRadius; i++)
        {
            printf("O");
        }
        printf("X\n");

        // Move ball
        if (ballX > width - ballRadius || ballX < 0)
        {
            ballXDir = -ballXDir;
        }
        if (ballY > height - ballRadius || ballY < 0)
        {
            ballYDir = -ballYDir;
        }
        ballX += ballXDir;
        ballY += ballYDir;

        // Move paddle
        if (ballY > paddleY)
        {
            if (ballX < paddleX)
            {
                paddleX -= 1;
            }
            else if (ballX > paddleX + paddleWidth)
            {
                paddleX += 1;
            }
        }
        if (ballY < paddleY)
        {
            if (ballX < paddleX)
            {
                paddleX += 1;
            }
            else if (ballX > paddleX + paddleWidth)
            {
                paddleX -= 1;
            }
        }

        // Check collision
        if (ballX == paddleX && abs(ballY - paddleY) == 1)
        {
            ballXDir *= -1;
        }
        if (ballX > width - ballRadius || ballX < 0 || ballY > height - ballRadius || ballY < 0)
        {
            ballXDir *= -1;
            ballYDir *= -1;
        }

        // Check win/lose
        if (ballY > height - ballRadius)
        {
            ballXDir *= -1;
            ballYDir *= -1;
            ballScore += 1;
            printf("Ball Score : %d\n", ballScore);
        }
        if (ballX > width - ballRadius)
        {
            ballXDir *= -1;
            ballYDir *= -1;
            paddleScore += 1;
            printf("Paddle Score : %d\n", paddleScore);
        }

        // Game loop end
        printf("\nPress any key to continue...\n");
        getchar();
    }
    return 0;
}