//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 50
#define HEIGHT 20

int main()
{
    // Game variables
    int x = 0, y = 0, score = 0, direction = 1, enemy_x = WIDTH / 2, enemy_y = HEIGHT - 1;
    char board[HEIGHT][WIDTH];

    // Initialize the board
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            board[i][j] = ' ';
        }
    }

    // Draw the spaceship
    board[y][x] = 'S';

    // Draw the enemy
    board[enemy_y][enemy_x] = 'E';

    // Game loop
    while (1)
    {
        // Move the spaceship
        x += direction;

        // Check if the spaceship has reached the edge of the screen
        if (x >= WIDTH - 1 || x <= 0)
        {
            direction *= -1;
        }

        // Update the enemy's position
        enemy_x += direction;

        // If the enemy has reached the spaceship, the game is over
        if (enemy_x >= x || enemy_x <= x)
        {
            printf("Game over! Your score is: %d", score);
            break;
        }

        // Draw the board
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Get the user's input
        int input = getchar();

        // If the user has pressed space, the spaceship moves up
        if (input == 32)
        {
            y--;
        }

        // If the user has pressed left arrow, the spaceship moves left
        else if (input == 258)
        {
            direction = -1;
        }

        // If the user has pressed right arrow, the spaceship moves right
        else if (input == 259)
        {
            direction = 1;
        }

        // Increment the score if the enemy has been destroyed
        if (board[enemy_y][enemy_x] == 'E' && board[y][x] == 'S')
        {
            score++;
            board[enemy_y][enemy_x] = ' ';
            enemy_x = WIDTH / 2;
            enemy_y--;
        }
    }

    return 0;
}