//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

int main()
{
    int x_paddle, y_paddle, x_ball, y_ball, direction, score_player, score_ai;

    // Initialize the game parameters
    x_paddle = 10;
    y_paddle = HEIGHT - 1;
    x_ball = WIDTH / 2;
    y_ball = HEIGHT / 2;
    direction = 1;
    score_player = 0;
    score_ai = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (score_player < 5 && score_ai < 5)
    {
        // Player's turn
        printf("Enter your move (w/a/s/d): ");
        char move = getchar();

        // AI's turn
        direction = rand() % 2 ? -1 : 1;
        y_ball += direction;

        // Check if the ball has hit the paddle
        if (x_ball >= x_paddle && y_ball >= y_paddle)
        {
            score_player++;
            printf("You won!\n");
        }
        else if (x_ball <= x_paddle && y_ball >= y_paddle)
        {
            score_ai++;
            printf("AI won!\n");
        }

        // Update the ball's position
        x_ball += direction;

        // Draw the game board
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == x_ball && y == y_ball)
                {
                    printf("O ");
                }
                else if (x == x_paddle && y == y_paddle)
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

        // Pause the game
        printf("Press any key to continue...");
        getchar();
    }

    // Final score
    printf("Game over! Final score: Player: %d, AI: %d", score_player, score_ai);

    return 0;
}