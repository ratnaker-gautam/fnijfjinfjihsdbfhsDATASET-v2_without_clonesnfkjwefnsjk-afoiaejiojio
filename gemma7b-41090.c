//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

#define PLAYER_WIDTH 2
#define PLAYER_HEIGHT 2

#define DIR_UP 0
#define DIR_RIGHT 1
#define DIR_DOWN 2
#define DIR_LEFT 3

int main()
{
    char map[MAP_WIDTH][MAP_HEIGHT] = {{'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '.'},
    {'.', ' ', 'S', ' ', ' ', ' ', ' ', ' ', ' ', '.'},
    {'.', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '.'},
    {'.', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '.'},
    {'.', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '.'},
    {'.', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '.'},
    {'.', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'}
    };

    int player_x = 0;
    int player_y = 2;
    int direction = DIR_RIGHT;

    while (1)
    {
        system("cls");

        for (int y = 0; y < MAP_HEIGHT; y++)
        {
            for (int x = 0; x < MAP_WIDTH; x++)
            {
                if (x == player_x && y == player_y)
                {
                    printf("P");
                }
                else
                {
                    printf(map[x][y]);
                }
            }

            printf("\n");
        }

        switch (direction)
        {
            case DIR_UP:
                player_y--;
                break;
            case DIR_RIGHT:
                player_x++;
                break;
            case DIR_DOWN:
                player_y++;
                break;
            case DIR_LEFT:
                player_x--;
                break;
        }

        if (map[player_x][player_y] == 'S')
        {
            printf("You win!");
            break;
        }

        if (player_x < 0 || player_x >= MAP_WIDTH || player_y < 0 || player_y >= MAP_HEIGHT)
        {
            printf("Game over!");
            break;
        }

        sleep(1);
    }

    return 0;
}