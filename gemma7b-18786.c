//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 63
#define TOP_BOUND 0
#define BOTTOM_BOUND 29

int main()
{
    int x, y, score = 0, direction = 1, alien_x = 0, alien_y = TOP_BOUND;

    // Initialize the alien's movement direction
    srand(time(NULL));
    direction = rand() % 2 ? -1 : 1;

    // Game loop
    while (1)
    {
        // Draw the screen
        system("clear");
        for (x = 0; x <= RIGHT_BOUND; x++)
        {
            for (y = 0; y <= BOTTOM_BOUND; y++)
            {
                if (x == alien_x && y == alien_y)
                {
                    printf("A");
                }
                else
                {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Move the alien
        alien_x += direction;

        // Check if the alien has reached the boundaries
        if (alien_x < LEFT_BOUND || alien_x > RIGHT_BOUND)
        {
            direction *= -1;
        }

        // Check if the alien has reached the bottom boundary
        if (alien_y == BOTTOM_BOUND)
        {
            // Game over
            printf("Game over! Your score is: %d", score);
            break;
        }

        // Update the score
        score++;

        // Sleep
        sleep(0.1);
    }

    return 0;
}