//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

#define PADDLE_WIDTH 8
#define PADDLE_HEIGHT 100

#define BALL_SIZE 10

int main()
{
    int x, y, dx, dy, score_a = 0, score_b = 0;
    char board[HEIGHT][WIDTH];
    int ai_paddle_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            board[y][x] = ' ';
        }
    }

    board[ai_paddle_y][0] = 'A';

    dx = 1;
    dy = -1;

    while (score_a < 5 && score_b < 5)
    {
        // Player's turn
        printf("Enter your move (x, y): ");
        scanf("%d %d", &x, &y);

        if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        {
            printf("Invalid move.\n");
            continue;
        }

        if (board[y][x] != ' ')
        {
            printf("That spot is already taken.\n");
            continue;
        }

        board[y][x] = 'P';

        // AI's turn
        ai_paddle_y += dy;

        if (ai_paddle_y < 0 || ai_paddle_y >= HEIGHT - PADDLE_HEIGHT)
        {
            dy *= -1;
        }

        board[ai_paddle_y][WIDTH - 1] = 'A';

        // Check if the ball has hit a paddle
        if (board[ai_paddle_y][WIDTH - 1] == 'P' || board[ai_paddle_y][WIDTH - 1] == 'A')
        {
            dx *= -1;
        }

        // Update the score
        if (board[0][x] == 'P')
        {
            score_a++;
        }
        else if (board[HEIGHT - 1][x] == 'P')
        {
            score_b++;
        }

        // Draw the board
        for (x = 0; x < WIDTH; x++)
        {
            for (y = 0; y < HEIGHT; y++)
            {
                printf("%c ", board[y][x]);
            }
            printf("\n");
        }

        printf("Score: A: %d, B: %d\n", score_a, score_b);
    }

    printf("Game over! Final score: A: %d, B: %d\n", score_a, score_b);

    return 0;
}