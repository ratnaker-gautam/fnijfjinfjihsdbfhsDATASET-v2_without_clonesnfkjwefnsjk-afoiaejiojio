//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 10
#define HEIGHT 20

#define PADDLE_SIZE 10
#define PADDLE_SPEED 5

int main()
{
    int x1 = 0, y1 = HEIGHT / 2 - PADDLE_SIZE / 2;
    int x2 = WIDTH - PADDLE_SIZE, y2 = HEIGHT / 2 - PADDLE_SIZE / 2;

    int ball_x = WIDTH / 2, ball_y = HEIGHT / 2;
    int ball_dx = rand() % 2 ? 1 : -1, ball_dy = 1;

    int score1 = 0, score2 = 0;

    while (score1 < 11 && score2 < 11)
    {
        // Player 1 move
        int move1 = getchar();

        switch (move1)
        {
            case 'w':
                y1--;
                break;
            case 's':
                y1++;
                break;
        }

        // Ball movement
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Collision detection
        if (ball_x >= x2 || ball_x <= x1)
        {
            ball_dx *= -1;
        }

        if (ball_y >= y2 || ball_y <= y1)
        {
            ball_dy *= -1;
        }

        // Player 2 move
        int move2 = getchar();

        switch (move2)
        {
            case 'w':
                y2--;
                break;
            case 's':
                y2++;
                break;
        }

        // Scoring
        if (ball_x >= x2)
        {
            score1++;
            ball_x = WIDTH / 2;
            ball_y = HEIGHT / 2;
        }

        if (ball_x <= x1)
        {
            score2++;
            ball_x = WIDTH / 2;
            ball_y = HEIGHT / 2;
        }

        // Draw the game
        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == ball_x && y == ball_y)
                {
                    printf("o ");
                }
                else if (x == x1 && y == y1)
                {
                    printf("P ");
                }
                else if (x == x2 && y == y2)
                {
                    printf("P ");
                }
                else
                {
                    printf(". ");
                }
            }

            printf("\n");
        }

        // Pause
        printf("Press any key to continue...");
        getchar();
    }

    // Game over
    system("clear");
    printf("Game Over!\n");
    printf("Score: %d - %d\n", score1, score2);

    return 0;
}