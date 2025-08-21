//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

int main()
{
    int x1 = WIDTH / 2;
    int y1 = HEIGHT - 1;
    int x2 = WIDTH / 2;
    int y2 = 0;

    char direction = 'r';
    int score1 = 0;
    int score2 = 0;

    time_t t;

    while (score1 < 11 && score2 < 11)
    {
        t = time(NULL);

        // Move the paddle
        switch (direction)
        {
            case 'r':
                x1++;
                break;
            case 'l':
                x1--;
                break;
            case 'u':
                y1--;
                break;
            case 'd':
                y1++;
                break;
        }

        // AI move
        if (x2 == x1 && y2 == y1)
        {
            direction = 'r';
        }
        else if (x2 == x1 && y2 == y1 - 1)
        {
            direction = 'd';
        }
        else if (x2 == x1 && y2 == y1 + 1)
        {
            direction = 'u';
        }

        // Collision detection
        if (x1 > WIDTH - 1)
        {
            direction = 'l';
            x1 = WIDTH - 1;
        }
        else if (x1 < 0)
        {
            direction = 'r';
            x1 = 0;
        }
        if (y1 < 0)
        {
            direction = 'u';
            y1 = 0;
        }
        if (y1 > HEIGHT - 1)
        {
            direction = 'd';
            y1 = HEIGHT - 1;
        }

        // Score update
        if (x2 == x1 && y2 == y1)
        {
            score1++;
        }
        if (x2 == x1 && y2 == y1)
        {
            score2++;
        }

        // Draw the game
        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == x1 && y == y1)
                {
                    printf("o");
                }
                else if (x == x2 && y == y2)
                {
                    printf("O");
                }
                else
                {
                    printf(".");
                }
            }
            printf("\n");
        }

        // Sleep
        sleep(t);
    }

    // Game over
    system("clear");
    printf("Game Over!");
    printf("\n");
    printf("Score: %d - %d", score1, score2);

    return 0;
}