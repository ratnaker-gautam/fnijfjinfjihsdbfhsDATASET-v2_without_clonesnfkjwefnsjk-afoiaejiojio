//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

int main()
{

    int board[WIDTH][HEIGHT] = {{0, 0, 1, 0, 0},
                              {0, 0, 1, 0, 0},
                              {0, 0, 1, 0, 0},
                              {0, 0, 1, 0, 0},
                              {0, 0, 1, 0, 0}};

    int player_x = 0;
    int player_y = 0;

    char direction = ' ';

    while (1)
    {
        system("clear");

        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == player_x && y == player_y)
                {
                    printf("P ");
                }
                else if (board[x][y] == 1)
                {
                    printf("# ");
                }
                else
                {
                    printf("  ");
                }
            }
            printf("\n");
        }

        switch (direction)
        {
            case 'w':
                player_y--;
                break;
            case 'a':
                player_x--;
                break;
            case 's':
                player_y++;
                break;
            case 'd':
                player_x++;
                break;
        }

        if (board[player_x][player_y] == 1)
        {
            printf("Game Over!\n");
            break;
        }

        if (player_x < 0 || player_x >= WIDTH)
        {
            printf("Game Over!\n");
            break;
        }

        if (player_y < 0 || player_y >= HEIGHT)
        {
            printf("Game Over!\n");
            break;
        }

        direction = ' ';
    }

    return 0;
}