//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50

#define UP_BOUND 0
#define DOWN_BOUND 20

#define BULLET_SPEED 3
#define SHIP_SPEED 1

int main()
{

    // Variables
    int x = RIGHT_BOUND / 2;
    int y = DOWN_BOUND / 2;
    int direction = 1;
    int bullets[5] = {0, 0, 0, 0, 0};
    int score = 0;

    // Game Loop
    while (1)
    {
        // Draw the screen
        draw_screen(x, y, bullets, score);

        // Move the ship
        x += direction * SHIP_SPEED;

        // Check if the ship has reached the bounds
        if (x < LEFT_BOUND || x > RIGHT_BOUND)
        {
            direction *= -1;
        }

        // Fire a bullet
        if (bullets[0] == 0 && getchar() == ' ')
        {
            bullets[0] = 1;
            bullets[1] = x;
            bullets[2] = y;
        }

        // Move the bullets
        for (int i = 0; i < 5; i++)
        {
            bullets[i] += BULLET_SPEED * direction;

            // Check if the bullet has reached the bounds
            if (bullets[i] < LEFT_BOUND || bullets[i] > RIGHT_BOUND)
            {
                bullets[i] = 0;
            }

            // Check if the bullet has hit the alien
            if (bullets[i] == x && bullets[i] >= y && bullets[i] <= y + 5)
            {
                bullets[i] = 0;
                score++;
            }
        }

        // Check if the player has lost
        if (y >= DOWN_BOUND)
        {
            printf("Game Over! Your score is: %d", score);
            break;
        }

        // Sleep for a while
        sleep(0.1);
    }

    return 0;
}

void draw_screen(int x, int y, int bullets[], int score)
{
    // Clear the screen
    system("clear");

    // Draw the ship
    printf("o ");

    // Draw the bullets
    for (int i = 0; i < 5; i++)
    {
        if (bullets[i] != 0)
        {
            printf("|");
        }
    }

    // Draw the score
    printf("\nScore: %d", score);
}