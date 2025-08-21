//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    system("clear");
    srand(time(NULL));
    int x = rand() % 20 + 1;
    int y = rand() % 10 + 1;
    int dx = 1;
    int dy = 1;
    int score = 0;
    int game_over = 0;

    // Game loop
    while (!game_over)
    {
        // Draw the spaceship
        printf("O ");
        for (int i = 0; i < x; i++)
        {
            printf("=");
        }
        printf("\n");

        // Move the spaceship
        x += dx;
        y += dy;

        // Check if the spaceship has hit a border
        if (x > 20 || x < 1)
        {
            dx *= -1;
        }
        if (y > 10 || y < 1)
        {
            dy *= -1;
        }

        // Check if the spaceship has hit the invader
        if (x == 10 && y == 5)
        {
            score++;
            printf("Congratulations! You have scored a point!\n");
            system("clear");
            x = rand() % 20 + 1;
            y = rand() % 10 + 1;
        }

        // Check if the spaceship has hit a wall
        if (x == 0 || x == 20)
        {
            game_over = 1;
            printf("Game Over! Your score is: %d\n", score);
        }

        // Pause the game
        sleep(1);
    }

    return 0;
}