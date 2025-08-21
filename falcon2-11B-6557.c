//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Initialize variables
    int width = 600, height = 400;
    int ball_x = 300, ball_y = 200;
    int paddle_y = 200;
    int paddle_x = 300;
    int paddle_width = 10, paddle_height = 80;
    int ball_width = 10, ball_height = 10;
    int score1 = 0, score2 = 0;
    int ball_speed_x = 2, ball_speed_y = 2;
    int paddle_speed = 5;

    // Initialize ball and paddle
    char ball[2][2] = {
        {'+', '|'},
        {'|', '|'}
    };
    char paddle[2][2] = {
        {'+', '|'},
        {'|', '|'}
    };

    // Initialize player 1 paddle
    paddle[0][0] = 'P';

    // Initialize AI opponent paddle
    int ai_paddle_x = width / 2 - paddle_width / 2;
    int ai_paddle_y = height - paddle_height;

    // Game loop
    while (1)
    {
        // Clear the screen
        system("cls");

        // Draw the ball
        printf("%c%c\n", ball[0][0], ball[0][1]);

        // Draw the paddle
        printf("%c%c\n", paddle[0][0], paddle[0][1]);

        // Check collision with left and right walls
        if (ball_x <= 0)
        {
            ball_speed_x = -ball_speed_x;
        }
        if (ball_x >= width)
        {
            ball_speed_x = -ball_speed_x;
        }

        // Check collision with top and bottom walls
        if (ball_y <= 0)
        {
            ball_speed_y = -ball_speed_y;
            score1++;
        }
        if (ball_y >= height)
        {
            ball_speed_y = -ball_speed_y;
            score2++;
        }

        // Update ball position
        ball_x += ball_speed_x;
        ball_y += ball_speed_y;

        // Check collision with paddles
        if (ball_y <= paddle_y + paddle_height && ball_x <= paddle_x + paddle_width)
        {
            if (ball_y + ball_height >= paddle_y && ball_x + ball_width >= paddle_x && ball_x - ball_width <= paddle_x + paddle_width)
            {
                ball_speed_x = -ball_speed_x;
            }
        }

        // Check collision with AI opponent paddle
        if (ball_y <= ai_paddle_y + paddle_height && ball_x <= ai_paddle_x + paddle_width)
        {
            if (ball_y + ball_height >= ai_paddle_y && ball_x + ball_width >= ai_paddle_x && ball_x - ball_width <= ai_paddle_x + paddle_width)
            {
                ball_speed_x = -ball_speed_x;
                ai_paddle_x = width / 2 - paddle_width / 2;
                ai_paddle_y = height - paddle_height;
            }
        }

        // Check for game over
        if (score1 >= 10 || score2 >= 10)
        {
            printf("%d %d\n", score1, score2);
            break;
        }

        // Update player 1 paddle position
        if (paddle_x <= 0)
        {
            paddle_x = 0;
        }
        if (paddle_x >= width)
        {
            paddle_x = width;
        }
        if (paddle_y <= 0)
        {
            paddle_y = 0;
        }
        if (paddle_y >= height)
        {
            paddle_y = height;
        }

        // Update AI opponent paddle position
        if (ai_paddle_x <= 0)
        {
            ai_paddle_x = 0;
        }
        if (ai_paddle_x >= width)
        {
            ai_paddle_x = width;
        }
        if (ai_paddle_y <= 0)
        {
            ai_paddle_y = 0;
        }
        if (ai_paddle_y >= height)
        {
            ai_paddle_y = height;
        }

        // Update paddle position
        if (paddle_y <= 0)
        {
            paddle_y = 0;
        }
        if (paddle_y >= height)
        {
            paddle_y = height;
        }

        // Move paddles
        paddle_x += paddle_speed;
        ai_paddle_x += paddle_speed;
    }

    return 0;
}