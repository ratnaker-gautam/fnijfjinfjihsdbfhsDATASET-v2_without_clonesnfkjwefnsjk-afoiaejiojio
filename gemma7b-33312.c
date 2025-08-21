//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

int main()
{
    int x = 0, y = 0, score = 0, game_over = 0;
    char board[HEIGHT][WIDTH] = {0};
    char invader[5][WIDTH] = {"^---^", "--^--", "----^", "--^--", "^---^"};

    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            board[i][j] = ' ';
        }
    }

    board[y][x] = '*';

    while (!game_over)
    {
        system("clear");

        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        printf("Score: %d", score);
        printf("\n");

        int direction = rand() % 3;

        switch (direction)
        {
            case 0:
                x--;
                break;
            case 1:
                x++;
                break;
            case 2:
                y++;
                break;
        }

        if (x < 0)
        {
            x = 0;
        }
        if (x >= WIDTH - 1)
        {
            x = WIDTH - 2;
        }
        if (y >= HEIGHT - 1)
        {
            game_over = 1;
        }

        board[y][x] = '*';
        board[y][x - 1] = ' ';

        score++;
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

    printf("Game Over! Your score: %d", score);

    return 0;
}