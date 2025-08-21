//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50

int main()
{
    int x, y, score = 0, direction = 1;
    char board[5][5] = {{'.', '.', '.', '.', '.'},
                              {'.', ' ', ' ', ' ', '.'},
                              {'.', ' ', ' ', ' ', '.'},
                              {'.', ' ', ' ', ' ', '.'},
                              {'.', '.', '.', '.', '.'}};

    // Initialize the invader
    x = 2;
    y = 0;

    // Game loop
    while (!board[y][x] && score < 10)
    {
        // Draw the board
        for (y = 0; y < 5; y++)
        {
            for (x = 0; x < 5; x++)
            {
                printf("%c ", board[y][x]);
            }
            printf("\n");
        }

        // Move the invader
        x += direction;

        // Check if the invader has reached a boundary
        if (x < LEFT_BOUND || x > RIGHT_BOUND)
        {
            direction *= -1;
        }

        // Shoot the invader
        if (board[y][x] == ' ')
        {
            board[y][x] = 'X';
            score++;
        }

        // Increment the invader's position
        board[y][x] = 'I';

        // Sleep for a while
        sleep(0.1);
    }

    // Game over
    printf("Game over! Your score is: %d", score);

    return 0;
}