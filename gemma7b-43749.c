//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define HEIGHT 21
#define WIDTH 80

int main()
{
    // Initialize variables
    int x1 = WIDTH / 2, y1 = HEIGHT / 2, x2 = WIDTH / 2, y2 = HEIGHT - 1;
    char direction1 = 'r', direction2 = 'l';
    int score1 = 0, score2 = 0;

    // Game loop
    while (score1 < 3 && score2 < 3)
    {
        // Draw the canvas
        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == x1 && y == y1)
                    printf("O");
                else if (x == x2 && y == y2)
                    printf("O");
                else
                    printf(".");
            }
            printf("\n");
        }

        // Move the paddles
        switch (direction1)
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

        switch (direction2)
        {
            case 'r':
                x2++;
                break;
            case 'l':
                x2--;
                break;
            case 'u':
                y2--;
                break;
            case 'd':
                y2++;
                break;
        }

        // Check if the ball has hit a paddle
        if (x1 == x2 && y1 == y2)
        {
            // Change direction of the ball
            direction1 *= -1;
            direction2 *= -1;
        }

        // Check if the ball has reached the edge of the canvas
        if (x1 < 0 || x1 >= WIDTH)
        {
            direction1 *= -1;
            score2++;
        }
        if (x2 < 0 || x2 >= WIDTH)
        {
            direction2 *= -1;
            score1++;
        }

        // Pause the game
        sleep(0.05);
    }

    // Game over
    system("clear");
    printf("Game Over!\n");
    printf("Score: %d - %d", score1, score2);

    return 0;
}