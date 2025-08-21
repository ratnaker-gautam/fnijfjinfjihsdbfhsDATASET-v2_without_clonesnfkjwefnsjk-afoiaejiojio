//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int ball_x = 400;
    int ball_y = 200;
    int paddle_x = 20;
    int paddle_y = 200;
    int paddle_height = 40;
    int paddle_width = 10;
    int ball_speed_x = 4;
    int ball_speed_y = 4;
    int score1 = 0;
    int score2 = 0;
    int ai_score = 0;
    int ai_paddle_x = 20;
    int ai_paddle_y = 200;
    int ai_paddle_height = 40;
    int ai_paddle_width = 10;

    int game_over = 0;

    srand(time(0));

    while (game_over == 0)
    {
        printf("AI Paddle: %d\n", ai_paddle_x);
        printf("Paddle: %d\n", paddle_x);
        printf("Ball: %d\n", ball_x);
        printf("Ball: %d\n", ball_y);

        printf("Score: %d - %d\n", score1, score2);

        if (ball_x <= 0 || ball_x >= 400 || ball_y <= 0 || ball_y >= 200)
        {
            game_over = 1;
            printf("AI Wins!\n");
        }
        else if (ball_x >= paddle_x && ball_x <= paddle_x + paddle_width && ball_y <= paddle_y && ball_y >= paddle_y - paddle_height)
        {
            ball_speed_x *= -1;
            if (ball_speed_y == 4)
            {
                ball_speed_y = -4;
            }
            else
            {
                ball_speed_y = 4;
            }
        }
        else if (ball_x <= ai_paddle_x && ball_x >= ai_paddle_x + ai_paddle_width && ball_y <= ai_paddle_y && ball_y >= ai_paddle_y - ai_paddle_height)
        {
            ball_speed_x *= -1;
            if (ball_speed_y == 4)
            {
                ball_speed_y = -4;
            }
            else
            {
                ball_speed_y = 4;
            }
        }
        else if (ball_x >= paddle_x + paddle_width && ball_x <= paddle_x + paddle_width + 1 && ball_y <= paddle_y && ball_y >= paddle_y - paddle_height + 1)
        {
            ball_speed_x *= -1;
            if (ball_speed_y == 4)
            {
                ball_speed_y = -4;
            }
            else
            {
                ball_speed_y = 4;
            }
        }
        else if (ball_x <= ai_paddle_x + ai_paddle_width && ball_x >= ai_paddle_x + ai_paddle_width + 1 && ball_y <= ai_paddle_y && ball_y >= ai_paddle_y - ai_paddle_height + 1)
        {
            ball_speed_x *= -1;
            if (ball_speed_y == 4)
            {
                ball_speed_y = -4;
            }
            else
            {
                ball_speed_y = 4;
            }
        }

        ball_x += ball_speed_x;
        ball_y += ball_speed_y;

        if (ball_y > 200)
        {
            ball_speed_y = 4;
        }
        else if (ball_y < 0)
        {
            ball_speed_y = -4;
        }

        if (ball_x >= 400)
        {
            score1++;
        }
        else if (ball_x <= 0)
        {
            score2++;
        }

        if (score1 == 3 || score2 == 3)
        {
            game_over = 1;
            printf("Player Wins!\n");
        }

        printf("AI Paddle: %d\n", ai_paddle_x);
        printf("Paddle: %d\n", paddle_x);
        printf("Ball: %d\n", ball_x);
        printf("Ball: %d\n", ball_y);

        printf("Score: %d - %d\n", score1, score2);

        sleep(1);
    }

    return 0;
}