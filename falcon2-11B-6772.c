//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <limits.h>

int main()
{
    // initialize variables
    int paddle_y = 0;
    int paddle_x = 160;
    int ball_y = 80;
    int ball_x = 80;
    int score_a = 0;
    int score_b = 0;
    int player_a_direction = 0; // 0 for up, 1 for down
    int player_b_direction = 0; // 0 for up, 1 for down

    // initialize paddle
    printf("Paddle Y position: %d\n", paddle_y);
    printf("Paddle X position: %d\n", paddle_x);

    // initialize ball
    printf("Ball Y position: %d\n", ball_y);
    printf("Ball X position: %d\n", ball_x);

    // initialize score
    printf("Score A: %d\n", score_a);
    printf("Score B: %d\n", score_b);

    // initialize direction
    printf("Player A direction: %d\n", player_a_direction);
    printf("Player B direction: %d\n", player_b_direction);

    // set random direction for player A
    srand(time(NULL));
    player_a_direction = 1 - rand() % 2;

    // set random direction for player B
    srand(time(NULL));
    player_b_direction = 1 - rand() % 2;

    // main game loop
    while (1)
    {
        // check for collisions
        if (ball_y == 0 || ball_y == 200 || ball_x == 0 || ball_x == 160)
        {
            // reset ball position
            ball_y = 80;
            ball_x = 80;

            // increase score for player A if ball hits paddle A
            if (ball_y <= paddle_y && ball_y >= paddle_y + 16 && ball_x >= paddle_x && ball_x <= paddle_x + 16)
            {
                score_a++;
                printf("Score A: %d\n", score_a);
            }

            // increase score for player B if ball hits paddle B
            else if (ball_y <= paddle_y + 16 && ball_y >= paddle_y + 32 && ball_x >= paddle_x && ball_x <= paddle_x + 16)
            {
                score_b++;
                printf("Score B: %d\n", score_b);
            }
        }

        // move ball
        ball_x += (ball_x - ball_y) * 0.1;
        ball_y += (ball_y - ball_x) * 0.1;

        // move player A's paddle
        if (player_a_direction == 0)
        {
            paddle_y -= 4;
        }
        else
        {
            paddle_y += 4;
        }

        // move player B's paddle
        if (player_b_direction == 0)
        {
            paddle_y -= 4;
        }
        else
        {
            paddle_y += 4;
        }

        // check for out of bounds
        if (paddle_y < 0 || paddle_y > 200)
        {
            printf("Player A out of bounds!\n");
            player_a_direction = 1 - player_a_direction;
        }
        if (paddle_y < 0 || paddle_y > 200)
        {
            printf("Player B out of bounds!\n");
            player_b_direction = 1 - player_b_direction;
        }
    }

    return 0;
}