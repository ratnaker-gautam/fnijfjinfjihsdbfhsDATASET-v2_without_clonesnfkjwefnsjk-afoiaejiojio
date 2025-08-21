//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 20

int main()
{
    system("clear");
    int x = 0, y = 0, direction = 1, food_x = 5, food_y = 5;
    char board[HEIGHT][WIDTH] = {'#'};

    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            if (i == food_x && j == food_y)
            {
                board[i][j] = 'F';
            }
            else if (board[i][j] == '#')
            {
                board[i][j] = '*';
            }
            else
            {
                board[i][j] = ' ';
            }
        }
    }

    board[x][y] = 'P';

    while (1)
    {
        switch (direction)
        {
            case 1:
                x++;
                break;
            case 2:
                x--;
                break;
            case 3:
                y++;
                break;
            case 4:
                y--;
                break;
        }

        if (board[x][y] == 'F')
        {
            printf("You win!\n");
            break;
        }
        else if (board[x][y] == '#')
        {
            printf("Game over!\n");
            break;
        }

        system("clear");
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        board[x][y] = 'P';
    }

    return 0;
}