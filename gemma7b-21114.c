//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

#define BALL_SIZE 10

#define BORDER_COLOR 0
#define BALL_COLOR 2

#define LEFT_WALL 0
#define RIGHT_WALL 1
#define TOP_WALL 2
#define BOTTOM_WALL 3

int main()
{
    int x_ball = WIDTH / 2;
    int y_ball = HEIGHT - 1;

    int direction = RIGHT_WALL;

    int board[HEIGHT][WIDTH] = {{0, 0, 0, 0, 0},
                              {0, BORDER_COLOR, BALL_COLOR, BORDER_COLOR, 0},
                              {0, BORDER_COLOR, BALL_COLOR, BORDER_COLOR, 0},
                              {0, BORDER_COLOR, BALL_COLOR, BORDER_COLOR, 0},
                              {0, 0, 0, 0, 0}};

    while (1)
    {
        switch (direction)
        {
            case LEFT_WALL:
                x_ball--;
                board[y_ball][x_ball] = BALL_COLOR;
                board[y_ball][x_ball - 1] = BALL_COLOR;
                direction = RIGHT_WALL;
                break;
            case RIGHT_WALL:
                x_ball++;
                board[y_ball][x_ball] = BALL_COLOR;
                board[y_ball][x_ball + 1] = BALL_COLOR;
                direction = LEFT_WALL;
                break;
            case TOP_WALL:
                y_ball--;
                board[y_ball][x_ball] = BALL_COLOR;
                board[y_ball - 1][x_ball] = BALL_COLOR;
                direction = BOTTOM_WALL;
                break;
            case BOTTOM_WALL:
                y_ball++;
                board[y_ball][x_ball] = BALL_COLOR;
                board[y_ball + 1][x_ball] = BALL_COLOR;
                direction = TOP_WALL;
                break;
        }

        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                printf("%d ", board[y][x]);
            }
            printf("\n");
        }

        if (board[y_ball][x_ball] == BORDER_COLOR)
        {
            printf("Game Over!");
            break;
        }
    }

    return 0;
}