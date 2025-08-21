//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

int main()
{
    int x_pos = WIDTH / 2;
    int y_pos = HEIGHT / 2;

    // AI opponent initialization
    int ai_x_pos = WIDTH / 2;
    int ai_y_pos = 0;
    int ai_speed = 5;

    // Game loop
    while (1)
    {
        // User input
        char input = getchar();

        // Move the paddle
        switch (input)
        {
            case 'w':
                y_pos--;
                break;
            case 's':
                y_pos++;
                break;
            case 'a':
                x_pos--;
                break;
            case 'd':
                x_pos++;
                break;
            default:
                break;
        }

        // AI opponent's move
        ai_y_pos += ai_speed;
        if (ai_y_pos > HEIGHT - 1)
            ai_y_pos = HEIGHT - 1;
        if (ai_y_pos < 0)
            ai_y_pos = 0;

        // Draw the game
        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == x_pos && y == y_pos)
                    printf("O");
                else if (x == ai_x_pos && y == ai_y_pos)
                    printf("X");
                else
                    printf(".");
            }
            printf("\n");
        }

        // Check if the game is over
        if (x_pos == ai_x_pos)
            printf("Game over!");
    }

    return 0;
}