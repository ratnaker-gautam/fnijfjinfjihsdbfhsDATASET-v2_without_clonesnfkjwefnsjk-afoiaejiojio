//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int main()
{
    int x = 0, y = 0, pac_x = 0, pac_y = 0, food_x = rand() % WIDTH, food_y = rand() % HEIGHT, score = 0;
    char board[WIDTH][HEIGHT] = {'#'};
    board[pac_x][pac_y] = 'P';
    board[food_x][food_y] = 'F';

    srand(time(NULL));

    while (!board[pac_x][pac_y] == '#')
    {
        int direction = rand() % 4;

        switch (direction)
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

        if (board[pac_x][pac_y] == 'F')
        {
            board[pac_x][pac_y] = 'p';
            food_x = rand() % WIDTH;
            food_y = rand() % HEIGHT;
            score++;
        }
        else
        {
            board[pac_x][pac_y] = 'p';
        }

        system("clear");
        for (int i = 0; i < WIDTH; i++)
        {
            for (int j = 0; j < HEIGHT; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        printf("Score: %d", score);
    }

    return 0;
}