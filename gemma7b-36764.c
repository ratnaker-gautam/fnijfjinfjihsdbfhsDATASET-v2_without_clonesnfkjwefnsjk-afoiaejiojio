//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50

#define invader_WIDTH 10
#define invader_HEIGHT 3

#define BULLET_WIDTH 5
#define BULLET_HEIGHT 1

#define BULLET_SPEED 5

int main()
{
    // Initialize variables
    int invader_x = 0;
    int invader_y = 0;
    int bullet_x = RIGHT_BOUND - BULLET_WIDTH;
    int bullet_y = invader_HEIGHT - BULLET_HEIGHT;
    int direction = 1;
    int score = 0;

    // Game loop
    while (1)
    {
        // Draw the game screen
        system("cls");
        for (int y = 0; y < invader_HEIGHT; y++)
        {
            for (int x = 0; x < invader_WIDTH; x++)
            {
                if (x == invader_x && y == invader_y)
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

        // Move the invader
        invader_x += direction;
        if (invader_x < LEFT_BOUND || invader_x > RIGHT_BOUND)
        {
            direction *= -1;
        }

        // Move the bullet
        bullet_x -= BULLET_SPEED;
        if (bullet_x < LEFT_BOUND)
        {
            bullet_x = RIGHT_BOUND - BULLET_WIDTH;
            bullet_y--;
        }

        // Check if the bullet has hit the invader
        if (bullet_x == invader_x && bullet_y == invader_y)
        {
            score++;
            bullet_x = RIGHT_BOUND - BULLET_WIDTH;
            bullet_y = invader_HEIGHT - BULLET_HEIGHT;
        }

        // Pause the game
        sleep(0.1);
    }

    // Game over
    printf("Game over! Your score is: %d", score);

    return 0;
}