//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

int main()
{
    int x1 = 0, y1 = HEIGHT / 2 - 1, x2 = WIDTH - 1, y2 = HEIGHT / 2 - 1;
    int ball_x = WIDTH / 2, ball_y = HEIGHT / 2, direction = 1;
    time_t t = time(NULL);

    while (x1 || y1 || x2 || y2)
    {
        system("clear");
        printf("Press any key to continue...");
        getchar();

        // Move the ball
        ball_x += direction * 2;
        if (ball_x >= WIDTH - 1) direction = -1;
        if (ball_x <= 0) direction = 1;

        // Move the paddles
        int move_y = rand() % 3 - 1;
        if (move_y) y1 += move_y;
        if (y1 < 0) y1 = 0;
        if (y1 >= HEIGHT - 1) y1 = HEIGHT - 1;

        // Draw the game
        printf("  ");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == ball_x && y == ball_y)
                    printf("O ");
                else if (x == x1 && y == y1)
                    printf("P ");
                else if (x == x2 && y == y2)
                    printf("P ");
                else
                    printf(" ");
            }
            printf("\n");
        }

        sleep(1);
    }

    return 0;
}