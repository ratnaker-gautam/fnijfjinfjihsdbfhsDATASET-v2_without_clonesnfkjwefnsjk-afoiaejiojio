//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int x, y, i, j, score = 0, game_over = 0;
    char board[5][11] = {{'.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
                              {'.', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '.'},
                              {'.', ' ', 'O', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '.'},
                              {'.', ' ', 'O', 'O', ' ', ' ', ' ', ' ', ' ', ' ', '.'},
                              {'.', '.', 'O', 'O', 'O', ' ', ' ', ' ', ' ', ' ', '.'}
                            };

    // Initialize the invader's position
    x = 2;
    y = 0;

    // Game loop
    while (!game_over)
    {
        // Display the board
        for (i = 0; i < 5; i++)
        {
            for (j = 0; j < 11; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Move the invader
        x++;
        if (x == 10)
        {
            x = 0;
            y++;
        }

        // Check if the invader has reached the bottom of the board
        if (y == 4)
        {
            game_over = 1;
        }

        // Check if the invader has collided with a wall
        if (board[y][x] == 'O')
        {
            game_over = 1;
        }

        // Place the invader on the board
        board[y][x] = 'O';

        // Increment the score
        score++;

        // Pause the game
        sleep(0.5);
    }

    // Game over message
    printf("Game over! Your score is: %d", score);

    return 0;
}