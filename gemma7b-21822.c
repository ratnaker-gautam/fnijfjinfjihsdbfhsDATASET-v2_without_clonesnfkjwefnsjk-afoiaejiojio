//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

int main()
{
    int x1 = 0, y1 = HEIGHT / 2, x2 = WIDTH - 1, y2 = HEIGHT / 2;
    int score1 = 0, score2 = 0;
    char key, direction, ai_direction;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (score1 < 11 && score2 < 11)
    {
        // Display the game board
        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == x1 && y == y1)
                    printf("O ");
                else if (x == x2 && y == y2)
                    printf("O ");
                else
                    printf(" ");
            }
            printf("\n");
        }

        // Get the user's input
        key = getchar();

        // Move the paddle
        switch (key)
        {
            case 'w':
                y1--;
                break;
            case 's':
                y1++;
                break;
            default:
                break;
        }

        // AI move
        ai_direction = (rand() % 2) ? 'w' : 's';
        switch (ai_direction)
        {
            case 'w':
                y2--;
                break;
            case 's':
                y2++;
                break;
            default:
                break;
        }

        // Check if the paddle has moved out of the bounds
        if (y1 < 0)
            y1 = 0;
        if (y1 >= HEIGHT - 1)
            y1 = HEIGHT - 1;
        if (y2 < 0)
            y2 = 0;
        if (y2 >= HEIGHT - 1)
            y2 = HEIGHT - 1;

        // Update the score
        if (x1 == x2)
        {
            score1++;
            score2++;
        }

        // Check if the game is over
        if (score1 == 11 || score2 == 11)
            break;
    }

    // Display the final score
    system("clear");
    printf("Game Over!\n");
    printf("Score: %d - %d", score1, score2);

    return 0;
}