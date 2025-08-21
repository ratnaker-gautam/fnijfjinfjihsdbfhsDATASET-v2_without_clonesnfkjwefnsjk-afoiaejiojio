//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

int main()
{
    int x, y, direction, score = 0, game_over = 0;
    char board[20][20] = {'#'};
    board[10][10] = 'P';
    board[10][11] = 'O';
    board[10][12] = 'O';
    board[11][10] = 'O';

    srand(time(NULL));
    direction = rand() % 4;

    while (!game_over)
    {
        system("clear");
        for (x = 0; x < 20; x++)
        {
            for (y = 0; y < 20; y++)
            {
                printf("%c ", board[x][y]);
            }
            printf("\n");
        }

        switch (direction)
        {
            case LEFT:
                board[x][y] = ' ';
                x--;
                board[x][y] = 'P';
                direction = rand() % 4;
                break;
            case RIGHT:
                board[x][y] = ' ';
                x++;
                board[x][y] = 'P';
                direction = rand() % 4;
                break;
            case UP:
                board[x][y] = ' ';
                y--;
                board[x][y] = 'P';
                direction = rand() % 4;
                break;
            case DOWN:
                board[x][y] = ' ';
                y++;
                board[x][y] = 'P';
                direction = rand() % 4;
                break;
        }

        if (board[x][y] == 'O')
        {
            score++;
            board[x][y] = ' ';
            board[x][y] = 'P';
            direction = rand() % 4;
        }

        if (board[x][y] == '#')
        {
            game_over = 1;
        }

        sleep(0.5);
    }

    system("clear");
    for (x = 0; x < 20; x++)
    {
        for (y = 0; y < 20; y++)
        {
            printf("%c ", board[x][y]);
        }
        printf("\n");
    }

    printf("Your score: %d", score);
    return 0;
}