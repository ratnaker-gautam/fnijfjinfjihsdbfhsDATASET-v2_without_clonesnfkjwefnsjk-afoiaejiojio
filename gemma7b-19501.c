//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50

int main()
{
    int x = 0, y = 0, direction = 1, score = 0;
    char board[10][50] = {0};

    // Draw the initial board
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < RIGHT_BOUND; j++)
        {
            board[i][j] = '#';
        }
    }

    // Place the invader
    board[y][x] = 'I';

    // Game loop
    while (!board[y][x] == 'O')
    {
        // Move the invader
        x += direction;

        // Check if the invader has reached the left or right bound
        if (x < LEFT_BOUND || x > RIGHT_BOUND)
        {
            direction *= -1;
        }

        // Draw the board
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < RIGHT_BOUND; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Check if the invader has hit the border
        if (board[y][x] == '#')
        {
            board[y][x] = 'O';
            score++;
        }

        // Get the user input
        int input = getchar();

        // Handle user input
        switch (input)
        {
            case 'w':
                y--;
                break;
            case 's':
                y++;
                break;
            case 'a':
                direction = -1;
                break;
            case 'd':
                direction = 1;
                break;
        }
    }

    // Game over
    printf("Game over! Your score is: %d", score);

    return 0;
}