//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

int main()
{
    int board[WIDTH][HEIGHT] = {{0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0}};

    int player_x = 0;
    int player_y = 0;

    // Initialize the paddle
    board[player_x][player_y] = 1;

    // Game loop
    while (1)
    {
        // Display the board
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                printf("%c ", board[x][y] ? '#' : '.');
            }
            printf("\n");
        }

        // Get the user input
        int move = getchar();

        // Move the paddle
        switch (move)
        {
            case 'w':
                player_y--;
                break;
            case 's':
                player_y++;
                break;
            case 'a':
                player_x--;
                break;
            case 'd':
                player_x++;
                break;
        }

        // Check if the paddle has moved out of the bounds
        if (player_x < 0 || player_x >= WIDTH || player_y < 0 || player_y >= HEIGHT)
        {
            // Game over
            break;
        }

        // Update the board
        board[player_x][player_y] = 1;
    }

    // Game over message
    printf("Game over!");

    return 0;
}