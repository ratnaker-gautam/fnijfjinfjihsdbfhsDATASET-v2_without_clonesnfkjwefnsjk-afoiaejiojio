//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20

int main()
{
    int x1 = WIDTH / 2, y1 = HEIGHT / 2, x2 = WIDTH - 1, y2 = HEIGHT - 1;
    char board[HEIGHT][WIDTH] = {{0}};
    board[y1][x1] = 'O';
    board[y2][x2] = 'O';

    time_t t = time(NULL);
    srand(t);

    int move = rand() % 2;
    int direction = rand() % 2;

    while (!board[y1][x1] || board[y2][x2] != 'O')
    {
        switch (move)
        {
            case 0:
                x1--;
                break;
            case 1:
                x1++;
                break;
        }

        switch (direction)
        {
            case 0:
                y1++;
                break;
            case 1:
                y1--;
                break;
        }

        board[y1][x1] = 'O';

        move = rand() % 2;
        direction = rand() % 2;
    }

    printf("Game Over!");

    return 0;
}