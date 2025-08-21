//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_Y 50
#define PADDLE_WIDTH 10
#define BALL_SIZE 10
#define BALL_SPEED 5

int main()
{
    int ball_x = 50, ball_y = 25, paddle_x = 0, paddle_y = MAX_PADDLE_Y - 10, score = 0, ai_score = 0;
    char direction = 'r';
    time_t t;

    // Initialize the AI paddle
    paddle_x = rand() % 70;
    paddle_y = MAX_PADDLE_Y - 10;

    // Game loop
    while (score < 5 && ai_score < 5)
    {
        t = time(NULL);
        sleep(0.05);

        // Move the ball
        ball_x += direction * BALL_SPEED;
        ball_y++;

        // Check if the ball has reached the edges of the court
        if (ball_x >= 79 - BALL_SIZE || ball_x <= 0)
        {
            direction *= -1;
        }

        // Check if the ball has reached the paddle
        if (ball_y >= paddle_y && ball_x >= paddle_x && ball_x <= paddle_x + PADDLE_WIDTH)
        {
            direction = 'r';
            ball_y--;
        }

        // Check if the ball has reached the AI paddle
        if (ball_y <= paddle_y && ball_x >= paddle_x && ball_x <= paddle_x + PADDLE_WIDTH)
        {
            direction = 'l';
            ball_y++;
        }

        // Update the AI paddle
        if (direction == 'r')
        {
            paddle_x++;
            if (paddle_x >= 70 - PADDLE_WIDTH)
            {
                paddle_x = 70 - PADDLE_WIDTH;
            }
        }
        else if (direction == 'l')
        {
            paddle_x--;
            if (paddle_x <= 0)
            {
                paddle_x = 0;
            }
        }

        // Draw the court
        system("clear");
        printf("Score: %d, AI Score: %d\n", score, ai_score);
        printf("   /\n"
               "  ;   :\n"
               "   \__)  /n"
               "     ||_|||\n"
               "       \\__) |\n"
               "       / |__) |\n"
               "       / |__) |\n"
               "       _||_|\n"
               "   /|__) \n"
               "  ; \__)  :\n"
               "   \__)  /n");

        // Check if the ball has reached the top or bottom of the court
        if (ball_y >= MAX_PADDLE_Y - BALL_SIZE || ball_y <= 0)
        {
            score++;
            ai_score++;
        }
    }

    // Game over
    system("clear");
    printf("Game Over!\n");
    printf("Final Score: %d, AI Score: %d\n", score, ai_score);

    return 0;
}