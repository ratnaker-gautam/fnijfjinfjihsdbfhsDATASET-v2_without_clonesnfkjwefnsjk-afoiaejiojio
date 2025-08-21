//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: happy
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20

#define BALL_SIZE 20

int main()
{
    int x_ball = WIDTH / 2;
    int y_ball = HEIGHT / 2;

    int x_paddle_1 = WIDTH / 2 - PADDLE_WIDTH / 2;
    int y_paddle_1 = HEIGHT - PADDLE_HEIGHT - 10;

    int x_paddle_2 = WIDTH / 2 + PADDLE_WIDTH / 2;
    int y_paddle_2 = 10;

    int direction_ball = 1;
    int direction_paddle_1 = -1;
    int direction_paddle_2 = 1;

    time_t t = time(NULL);
    srand(t);

    while (!((x_ball >= WIDTH - BALL_SIZE) || (x_ball <= 0)))
    {
        // Move the ball
        x_ball += direction_ball * rand() % 5;
        y_ball += direction_ball * rand() % 5;

        // Move the paddles
        if (direction_paddle_1 * y_paddle_1 < 0)
        {
            y_paddle_1 += direction_paddle_1 * rand() % 3;
        }

        if (direction_paddle_2 * y_paddle_2 > 0)
        {
            y_paddle_2 += direction_paddle_2 * rand() % 3;
        }

        // Draw the screen
        system("clear");
        printf("           /\n");
        printf("          ||\\/\\n");
        printf("           \\__) \n");
        printf("           /|__)\n");
        printf("           / |__)\n");
        printf("           /__) \n");
        printf("           / |__)\n");
        printf("           \\__) \n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");
        printf("           / \__)\n");

        sleep(0.1);
    }

    return 0;
}