//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

int main()
{
    int x1 = 10, y1 = HEIGHT / 2, x2 = WIDTH - 10, y2 = HEIGHT / 2;
    int ball_x = WIDTH / 2, ball_y = HEIGHT / 2, direction = 1;
    int score1 = 0, score2 = 0;
    char board[HEIGHT][WIDTH];

    // Initialize the board
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            board[i][j] = ' ';
        }
    }

    // Draw the paddles and the ball
    board[y1][x1] = 'A';
    board[y2][x2] = 'B';
    board[ball_y][ball_x] = 'O';

    // Game loop
    while (score1 < 5 && score2 < 5)
    {
        // Move the ball
        ball_x += direction * 2;

        // Bounce the ball off the walls
        if (ball_x < 0 || ball_x >= WIDTH)
        {
            direction *= -1;
        }

        // Move the paddles
        if (board[y1 - 1][x1] == 'O')
        {
            y1--;
        }
        else if (board[y1 + 1][x1] == 'O')
        {
            y1++;
        }

        // Check if the ball has hit a paddle
        if (board[ball_y][ball_x] == 'A' || board[ball_y][ball_x] == 'B')
        {
            direction *= -1;
            score1++;
            score2++;
        }

        // Draw the board
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Pause
        sleep(0.1);
    }

    // Game over
    printf("Game over! Score: %d - %d", score1, score2);

    return 0;
}