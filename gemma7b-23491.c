//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_SIZE 5
#define PACMAN_SPEED 5

#define FOOD_SIZE 3
#define FOOD_AMOUNT 10

#define WALL_SIZE 1

#define DELAY 200

int main()
{
    int x = 0, y = 0, pac_x = MAP_WIDTH / 2, pac_y = MAP_HEIGHT - 1, food_x = rand() % MAP_WIDTH, food_y = rand() % MAP_HEIGHT, food_amount = FOOD_AMOUNT, wall_x = 0, wall_y = 0, score = 0;

    system("clear");

    char map[MAP_HEIGHT][MAP_WIDTH] = { 0 };

    for (int i = 0; i < MAP_HEIGHT; i++)
    {
        for (int j = 0; j < MAP_WIDTH; j++)
        {
            map[i][j] = '#';
        }
    }

    map[pac_y][pac_x] = 'P';
    map[food_y][food_x] = 'F';

    while (score < FOOD_AMOUNT)
    {
        system("clear");

        for (int i = 0; i < MAP_HEIGHT; i++)
        {
            for (int j = 0; j < MAP_WIDTH; j++)
            {
                if (map[i][j] == '#')
                {
                    printf("%c", map[i][j]);
                }
                else if (map[i][j] == 'P')
                {
                    printf("%c", map[i][j]);
                }
                else if (map[i][j] == 'F')
                {
                    printf("%c", map[i][j]);
                }
                else
                {
                    printf(" ");
                }
            }

            printf("\n");
        }

        int dir = rand() % 4;

        switch (dir)
        {
            case 0:
                pac_y--;
                break;
            case 1:
                pac_x++;
                break;
            case 2:
                pac_y++;
                break;
            case 3:
                pac_x--;
                break;
        }

        if (map[pac_y][pac_x] == 'F')
        {
            map[pac_y][pac_x] = 'O';
            food_amount--;
            score++;
        }
        else if (map[pac_y][pac_x] == '#')
        {
            // Game Over
            break;
        }

        map[pac_y][pac_x] = 'P';

        sleep(DELAY);
    }

    system("clear");

    printf("Game Over!\n");
    printf("Your score: %d", score);

    return 0;
}