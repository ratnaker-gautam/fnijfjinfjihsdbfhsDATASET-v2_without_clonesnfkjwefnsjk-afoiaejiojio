//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2
#define PADDLE_SIZE 10

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
                                {0, 1, 1, 1, 0},
                                {0, 1, 1, 1, 0},
                                {0, 1, 1, 1, 0},
                                {0, 0, 0, 0, 0}};

    int ball_x = 2;
    int ball_y = 2;
    int paddle_x = 1;
    int paddle_y = 0;

    int direction = 1;

    time_t t = time(NULL);

    while (board[ball_y][ball_x] == 0)
    {
        int time_taken = time(NULL) - t;

        system("clear");

        draw_board(board, BALL_SIZE, PADDLE_SIZE);

        if (direction == 1)
        {
            ball_x++;
        }
        else if (direction == 2)
        {
            ball_x--;
        }
        else if (direction == 3)
        {
            ball_y++;
        }
        else if (direction == 4)
        {
            ball_y--;
        }

        if (ball_x == BOARD_SIZE - 1 || ball_x == 0)
        {
            direction *= -1;
        }

        if (ball_y == BOARD_SIZE - 1)
        {
            // Game Over
            break;
        }

        t = time(NULL);
    }

    system("clear");

    draw_board(board, BALL_SIZE, PADDLE_SIZE);

    printf("Game Over!");

    return 0;
}

void draw_board(int **board, int ball_size, int paddle_size)
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == 1)
            {
                printf("O ");
            }
            else if (board[i][j] == 2)
            {
                printf("P ");
            }
            else
            {
                printf(". ");
            }
        }

        printf("\n");
    }
}