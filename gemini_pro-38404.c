//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int main()
{
    // Initialize the game state
    int playerX = WIDTH / 2;
    int playerY = HEIGHT - 2;
    int playerLives = 3;
    int playerScore = 0;

    int invadersX[10];
    int invadersY[10];
    int invadersDir = 1;
    int invadersSpeed = 1;

    int bulletsX[10];
    int bulletsY[10];
    int bulletsDir = 1;
    int bulletsSpeed = 2;

    int gameOver = 0;

    // Initialize the game window
    system("clear");
    printf("Space Invaders\n");
    printf("============\n");
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            printf(" ");
        }
        printf("\n");
    }

    // Game loop
    while (!gameOver)
    {
        // Handle player input
        int key = getchar();
        switch (key)
        {
        case 'a':
            playerX--;
            break;
        case 'd':
            playerX++;
            break;
        case 'w':
            playerY--;
            break;
        case 's':
            playerY++;
            break;
        case ' ':
            // Fire a bullet
            for (int i = 0; i < 10; i++)
            {
                if (bulletsY[i] == 0)
                {
                    bulletsX[i] = playerX;
                    bulletsY[i] = playerY - 1;
                    break;
                }
            }
            break;
        }

        // Update the game state
        // Move the invaders
        for (int i = 0; i < 10; i++)
        {
            invadersX[i] += invadersDir * invadersSpeed;
            if (invadersX[i] < 0 || invadersX[i] > WIDTH - 1)
            {
                invadersDir *= -1;
                invadersY[i]++;
            }
        }

        // Move the bullets
        for (int i = 0; i < 10; i++)
        {
            if (bulletsY[i] > 0)
            {
                bulletsY[i] -= bulletsDir * bulletsSpeed;
            }
            if (bulletsY[i] < 0)
            {
                bulletsY[i] = 0;
            }
        }

        // Check for collisions
        for (int i = 0; i < 10; i++)
        {
            if (bulletsX[i] == invadersX[i] && bulletsY[i] == invadersY[i])
            {
                invadersY[i] = 0;
                bulletsY[i] = 0;
                playerScore += 10;
            }
        }

        if (invadersY[0] == playerY)
        {
            gameOver = 1;
        }

        // Draw the game state
        system("clear");
        printf("Space Invaders\n");
        printf("============\n");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == playerX && y == playerY)
                {
                    printf("O");
                }
                else if (y == HEIGHT - 1)
                {
                    printf("=");
                }
                else
                {
                    for (int i = 0; i < 10; i++)
                    {
                        if (x == invadersX[i] && y == invadersY[i])
                        {
                            printf("A");
                            break;
                        }
                    }
                    for (int i = 0; i < 10; i++)
                    {
                        if (x == bulletsX[i] && y == bulletsY[i])
                        {
                            printf("|");
                            break;
                        }
                    }
                    if (x == 0 || x == WIDTH - 1)
                    {
                        printf("#");
                    }
                    else
                    {
                        printf(" ");
                    }
                }
            }
            printf("\n");
        }

        // Display the game stats
        printf("Lives: %d\n", playerLives);
        printf("Score: %d\n", playerScore);

        // Sleep for a bit
        usleep(100000);
    }

    // Game over
    printf("Game over!\n");
    printf("Your score: %d\n", playerScore);

    return 0;
}