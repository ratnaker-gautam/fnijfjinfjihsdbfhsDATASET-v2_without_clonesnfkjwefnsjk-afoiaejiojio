//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 20

int main()
{
    int x = 0, y = 0, dx = 1, dy = 1, food_x = WIDTH / 2, food_y = HEIGHT / 2, score = 0;
    char board[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++)
    {
        for (int j = 0; j < HEIGHT; j++)
        {
            board[i][j] = '-';
        }
    }

    board[food_x][food_y] = 'F';

    while (score < 10)
    {
        system("clear");

        for (int i = 0; i < WIDTH; i++)
        {
            for (int j = 0; j < HEIGHT; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        switch (board[x][y])
        {
            case '-':
                board[x][y] = 'P';
                x += dx;
                y += dy;
                break;
            case 'F':
                board[x][y] = 'O';
                score++;
                food_x = rand() % WIDTH;
                food_y = rand() % HEIGHT;
                board[food_x][food_y] = 'F';
                break;
            default:
                break;
        }

        sleep(0.1);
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

    printf("Game Over! Your Score: %d", score);

    return 0;
}