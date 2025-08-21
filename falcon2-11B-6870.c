//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

const int WIDTH = 800, HEIGHT = 600;
const int RADIUS = 10;
const int SPEED = 5;

int main(void)
{
    // Initialize window
    srand(time(NULL));

    printf("Welcome to Pong! \n");

    int playerX = WIDTH / 2 - RADIUS;
    int playerY = HEIGHT / 2 - RADIUS;
    int playerX_change = 0;
    int playerY_change = 0;

    int opponentX = WIDTH / 2 - RADIUS;
    int opponentY = HEIGHT / 2 - RADIUS;
    int opponentX_change = 0;
    int opponentY_change = 0;

    // Game loop
    while (1)
    {
        // Clear screen
        system("cls");

        // Draw paddles
        printf("Player X: (%d, %d)\n", playerX, playerY);
        printf("Opponent X: (%d, %d)\n", opponentX, opponentY);

        // Player movement
        if (playerX > 0)
            playerX -= playerX_change;
        else if (playerX < WIDTH - RADIUS)
            playerX += playerX_change;
        if (playerY > 0)
            playerY -= playerY_change;
        else if (playerY < HEIGHT - RADIUS)
            playerY += playerY_change;

        // Opponent movement
        if (opponentX > 0)
            opponentX -= opponentX_change;
        else if (opponentX < WIDTH - RADIUS)
            opponentX += opponentX_change;
        if (opponentY > 0)
            opponentY -= opponentY_change;
        else if (opponentY < HEIGHT - RADIUS)
            opponentY += opponentY_change;

        // Ball movement
        if (playerY < opponentY)
            opponentY -= SPEED;
        else if (playerY > opponentY)
            opponentY += SPEED;

        // Check for collision
        if ((playerX <= opponentX + RADIUS && playerX + RADIUS >= opponentX) &&
            (playerY <= opponentY + RADIUS && playerY + RADIUS >= opponentY))
        {
            // Reset ball position
            opponentY = HEIGHT / 2 - RADIUS;
            opponentX = WIDTH / 2 - RADIUS;

            // Increase player score
            playerX_change = SPEED;
            playerY_change = SPEED;
        }
        else if ((opponentX <= playerX + RADIUS && opponentX + RADIUS >= playerX) &&
                (opponentY <= playerY + RADIUS && opponentY + RADIUS >= playerY))
        {
            // Reset ball position
            playerX = WIDTH / 2 - RADIUS;
            playerY = HEIGHT / 2 - RADIUS;

            // Increase opponent score
            opponentX_change = SPEED;
            opponentY_change = SPEED;
        }

        // Print output
        printf("Player X: (%d, %d)\n", playerX, playerY);
        printf("Opponent X: (%d, %d)\n", opponentX, opponentY);

        // Sleep for 20 ms
        usleep(20000);
    }

    return 0;
}