//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

int main()
{
    system("clear");
    srand(time(NULL));

    // Game Variables
    int score = 0;
    int lives = 3;
    int aliens_x = 0;
    int aliens_y = 0;

    // Initialize the grid
    int grid[HEIGHT][WIDTH] = {0};

    // Place the aliens
    grid[aliens_y][aliens_x] = 1;

    // Draw the grid
    for(int y = 0; y < HEIGHT; y++)
    {
        for(int x = 0; x < WIDTH; x++)
        {
            if(grid[y][x] == 1)
            {
                printf("O ");
            }
            else
            {
                printf(". ");
            }
        }
        printf("\n");
    }

    // Game Loop
    while(lives > 0)
    {
        // Move the aliens
        aliens_x++;
        if(aliens_x >= WIDTH - 1)
        {
            aliens_y++;
            aliens_x = 0;
        }

        // Shoot the aliens
        int shoot_x = rand() % WIDTH;
        int shoot_y = 0;

        // Check if the shot is valid
        if(grid[shoot_y][shoot_x] == 1)
        {
            // Destroy the alien
            grid[shoot_y][shoot_x] = 0;

            // Increment the score
            score++;

            // Print the grid
            system("clear");
            for(int y = 0; y < HEIGHT; y++)
            {
                for(int x = 0; x < WIDTH; x++)
                {
                    if(grid[y][x] == 1)
                    {
                        printf("O ");
                    }
                    else
                    {
                        printf(". ");
                    }
                }
                printf("\n");
            }

            // Display the score
            printf("Score: %d", score);
        }

        // Check if the alien has reached the bottom
        if(aliens_y >= HEIGHT - 1)
        {
            // Game Over
            lives = 0;
        }

        // Pause the game
        sleep(0.5);
    }

    // Game Over
    system("clear");
    printf("Game Over!");
    printf("Your score: %d", score);

    return 0;
}