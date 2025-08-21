//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 10
#define HEIGHT 20

int main()
{
    int x_pos = 5, y_pos = HEIGHT / 2, ball_x = WIDTH / 2, ball_y = HEIGHT - 1, direction = 1, score = 0, ai_score = 0;

    // Game Loop
    while (score < 5 && ai_score < 5)
    {
        // AI Move
        int ai_direction = rand() % 2 ? -1 : 1;
        ball_y += ai_direction;

        // Ball Movement
        ball_x += direction;
        if (ball_x >= WIDTH - 1)
            direction = -1;
        else if (ball_x <= 0)
            direction = 1;

        // Collision with paddle
        if (ball_y == y_pos - 1)
        {
            direction *= -1;
            score++;
        } else if (ball_y == y_pos + 1)
        {
            direction *= -1;
            ai_score++;
        }

        // Draw the Game
        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == ball_x && y == ball_y)
                    printf("O ");
                else if (x == x_pos && y == y_pos)
                    printf("P ");
                else
                    printf(". ");
            }
            printf("\n");
        }

        // Scoreboard
        printf("Score: %d | AI Score: %d", score, ai_score);
    }

    // Game Over
    system("clear");
    printf("Game Over!");
    return 0;
}