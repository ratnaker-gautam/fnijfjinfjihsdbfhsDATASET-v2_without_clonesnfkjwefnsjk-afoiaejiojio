//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2
#define PADDLE_SIZE 4

int main()
{
    // Board setup
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0}};

    // Ball position
    int ball_x = BOARD_SIZE / 2;
    int ball_y = BOARD_SIZE - 1;

    // Paddle position
    int paddle_x = 0;
    int paddle_y = BOARD_SIZE - 1;

    // Game loop
    int game_over = 0;
    while (!game_over)
    {
        // Draw the board
        for (int y = 0; y < BOARD_SIZE; y++)
        {
            for (int x = 0; x < BOARD_SIZE; x++)
            {
                if (board[y][x] == 1)
                {
                    printf("+");
                }
                else if (board[y][x] == 2)
                {
                    printf("O");
                }
                else
                {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Move the ball
        ball_x++;
        if (ball_x == BOARD_SIZE - BALL_SIZE)
        {
            ball_x--;
            ball_y--;
        }

        // Check if the ball has hit the paddle
        if (ball_x == paddle_x && ball_y == paddle_y)
        {
            // Ball has hit the paddle, change direction
            ball_x--;
            ball_y++;
        }

        // Check if the ball has hit the border
        if (ball_x < 0 || ball_x >= BOARD_SIZE - BALL_SIZE)
        {
            // Ball has hit the border, game over
            game_over = 1;
        }

        // Sleep for a while
        sleep(1);
    }

    // Game over message
    printf("Game over!");

    return 0;
}